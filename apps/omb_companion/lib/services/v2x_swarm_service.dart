import 'dart:async';
import 'dart:convert';
import 'dart:io';
import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';
import 'package:http/http.dart' as http;
import 'package:shared_preferences/shared_preferences.dart';

class V2xSwarmEvent {
  final String msgType; // 'SPATEM', 'DENM', 'CAM', 'ESS_BRAKE'
  final int stationId;
  final int causeCode;
  final double latitude;
  final double longitude;
  final int distanceM;
  final DateTime timestamp;

  V2xSwarmEvent({
    required this.msgType,
    required this.stationId,
    required this.causeCode,
    required this.latitude,
    required this.longitude,
    required this.distanceM,
    DateTime? timestamp,
  }) : timestamp = timestamp ?? DateTime.now().toUtc();

  Map<String, dynamic> toGeoJsonFeature() => {
        'type': 'Feature',
        'geometry': {
          'type': 'Point',
          'coordinates': [longitude, latitude],
        },
        'properties': {
          'source': 'OpenMotorBridge-CITS-5G9',
          'msg_type': msgType,
          'station_id': stationId,
          'cause_code': causeCode,
          'distance_m': distanceM,
          'timestamp_utc': timestamp.toIso8601String(),
        },
      };
}

/// Manages REQ-36 OpenTrafficMap (cits-to-go / GeoJSON) V2X crowd upload
/// and Play-Protect-safe Waze Broadcast-Intent integration
/// (`bar.f0o.omb.ACTION_WAZE_REPORT` for Tasker/MacroDroid/AutoInput or helper APK).
class V2xSwarmService extends ChangeNotifier {
  static const MethodChannel _wazeChannel = MethodChannel('bar.f0o.omb/waze');

  static const String prefOtmEnabled = 'omb_otm_enabled';
  static const String prefOtmEndpoint = 'omb_otm_endpoint';
  static const String prefWazeAutoClick = 'omb_waze_autoclick_enabled';

  static const String defaultOtmEndpoint = 'https://api.opentrafficmap.org/v1/cits/events';

  bool _otmEnabled = true;
  String _otmEndpoint = defaultOtmEndpoint;
  bool _wazeBroadcastEnabled = false;
  bool _wazeInstalled = false;

  int _uploadedCount = 0;
  int _queuedCount = 0;
  int _wazeTriggerCount = 0;
  String _lastStatus = 'Bereit (wartet auf 5.9 GHz V2X / IMU-Trigger)';

  final List<V2xSwarmEvent> _offlineQueue = [];
  Timer? _retryTimer;

  bool get otmEnabled => _otmEnabled;
  String get otmEndpoint => _otmEndpoint;
  bool get wazeBroadcastEnabled => _wazeBroadcastEnabled;
  bool get wazeInstalled => _wazeInstalled;
  int get uploadedCount => _uploadedCount;
  int get queuedCount => _queuedCount;
  int get wazeTriggerCount => _wazeTriggerCount;
  String get lastStatus => _lastStatus;

  V2xSwarmService() {
    _loadPrefs();
    _retryTimer = Timer.periodic(const Duration(seconds: 30), (_) => flushOfflineQueue());
  }

  @override
  void dispose() {
    _retryTimer?.cancel();
    super.dispose();
  }

  Future<void> _loadPrefs() async {
    final prefs = await SharedPreferences.getInstance();
    _otmEnabled = prefs.getBool(prefOtmEnabled) ?? true;
    _otmEndpoint = prefs.getString(prefOtmEndpoint) ?? defaultOtmEndpoint;
    _wazeBroadcastEnabled = prefs.getBool(prefWazeAutoClick) ?? false;
    await refreshWazeStatus();
  }

  Future<void> setOtmConfig({bool? enabled, String? endpoint}) async {
    final prefs = await SharedPreferences.getInstance();
    if (enabled != null) {
      _otmEnabled = enabled;
      await prefs.setBool(prefOtmEnabled, _otmEnabled);
    }
    if (endpoint != null && endpoint.trim().isNotEmpty) {
      _otmEndpoint = endpoint.trim();
      await prefs.setString(prefOtmEndpoint, _otmEndpoint);
    }
    notifyListeners();
  }

  Future<void> setWazeBroadcastEnabled(bool enabled) async {
    _wazeBroadcastEnabled = enabled;
    final prefs = await SharedPreferences.getInstance();
    await prefs.setBool(prefWazeAutoClick, enabled);
    await refreshWazeStatus();
  }

  Future<void> refreshWazeStatus() async {
    if (!Platform.isAndroid) {
      notifyListeners();
      return;
    }
    try {
      _wazeInstalled = await _wazeChannel.invokeMethod<bool>('isWazeInstalled') ?? false;
    } catch (_) {}
    notifyListeners();
  }

  Future<bool> openWazeApp() async {
    if (!Platform.isAndroid) return false;
    try {
      return await _wazeChannel.invokeMethod<bool>('openWaze') ?? false;
    } catch (_) {
      return false;
    }
  }

  /// Processes an incoming V2X / ESS hazard event from OpenMotorBridge:
  /// 1. Uploads anonymized GeoJSON to OpenTrafficMap (with offline queue fallback)
  /// 2. Optionally dispatches `bar.f0o.omb.ACTION_WAZE_REPORT` broadcast intent
  Future<void> handleIncomingHazard(V2xSwarmEvent event) async {
    if (_otmEnabled) {
      final ok = await _postEventToOpenTrafficMap(event);
      if (!ok) {
        if (_offlineQueue.length < 64) {
          _offlineQueue.add(event);
          _queuedCount = _offlineQueue.length;
        }
      }
    }

    if (_wazeBroadcastEnabled &&
        (event.msgType == 'DENM' || event.msgType == 'ESS_BRAKE')) {
      final hazardType = _mapCauseCodeToWazeType(event.causeCode, event.msgType);
      await triggerWazeHazardReport(
        hazardType,
        latitude: event.latitude,
        longitude: event.longitude,
        causeCode: event.causeCode,
        msgType: event.msgType,
      );
    }
    notifyListeners();
  }

  String _mapCauseCodeToWazeType(int causeCode, String msgType) {
    if (msgType == 'ESS_BRAKE') return 'hazard';
    switch (causeCode) {
      case 97: // ETSI DENM Collision / Accident
        return 'accident';
      case 3: // Roadworks
        return 'roadwork';
      case 1: // Traffic Jam
        return 'traffic';
      case 95: // Emergency Vehicle
        return 'police';
      default:
        return 'hazard';
    }
  }

  Future<bool> _postEventToOpenTrafficMap(V2xSwarmEvent event) async {
    try {
      final uri = Uri.parse(_otmEndpoint);
      final response = await http
          .post(
            uri,
            headers: {
              'Content-Type': 'application/geo+json',
              'User-Agent': 'OpenMotorBridge-Companion/1.0 (cits-to-go)',
            },
            body: jsonEncode(event.toGeoJsonFeature()),
          )
          .timeout(const Duration(seconds: 6));

      if (response.statusCode >= 200 && response.statusCode < 300) {
        _uploadedCount++;
        _lastStatus = 'OpenTrafficMap Upload OK (${event.msgType} #${event.stationId})';
        return true;
      }
      _lastStatus = 'OpenTrafficMap HTTP ${response.statusCode} -> gepuffert';
    } catch (e) {
      _lastStatus = 'OpenTrafficMap Offline -> Event gepuffert';
    }
    return false;
  }

  Future<void> flushOfflineQueue() async {
    if (!_otmEnabled || _offlineQueue.isEmpty) return;
    while (_offlineQueue.isNotEmpty) {
      final ev = _offlineQueue.first;
      final ok = await _postEventToOpenTrafficMap(ev);
      if (!ok) break;
      _offlineQueue.removeAt(0);
    }
    _queuedCount = _offlineQueue.length;
    notifyListeners();
  }

  Future<bool> triggerWazeHazardReport(
    String hazardType, {
    double latitude = 0.0,
    double longitude = 0.0,
    int causeCode = 0,
    String msgType = 'DENM',
    bool launchWaze = false,
    bool bypassCooldown = false,
  }) async {
    if (!Platform.isAndroid) return false;
    try {
      final ok = await _wazeChannel.invokeMethod<bool>('triggerWazeReport', {
            'hazardType': hazardType,
            'latitude': latitude,
            'longitude': longitude,
            'causeCode': causeCode,
            'msgType': msgType,
            'launchWaze': launchWaze,
            'bypassCooldown': bypassCooldown,
          }) ??
          false;
      if (ok) {
        _wazeTriggerCount++;
        _lastStatus = 'Waze Broadcast gesendet (ACTION_WAZE_REPORT: $hazardType)';
        notifyListeners();
      }
      return ok;
    } catch (e) {
      debugPrint('Waze Broadcast trigger failed: $e');
      return false;
    }
  }
}
