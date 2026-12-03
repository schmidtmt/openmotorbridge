import 'dart:async';
import 'dart:io';
import 'package:flutter/foundation.dart';
import 'package:flutter/services.dart';
import 'package:shared_preferences/shared_preferences.dart';
import 'ble_bridge_service.dart';
import 'proxy_service.dart';

class HotspotStatus {
  final bool active;
  final String mode; // 'system_tether', 'local_only_5g', 'inactive'
  final String ssid;
  final String passphrase;
  final bool band5Ghz;
  final bool hasCellularData;
  final String gatewayIp;
  final String error;

  const HotspotStatus({
    required this.active,
    required this.mode,
    required this.ssid,
    required this.passphrase,
    required this.band5Ghz,
    required this.hasCellularData,
    required this.gatewayIp,
    required this.error,
  });

  factory HotspotStatus.inactive([String ssid = '', String pass = '']) => HotspotStatus(
        active: false,
        mode: 'inactive',
        ssid: ssid,
        passphrase: pass,
        band5Ghz: false,
        hasCellularData: false,
        gatewayIp: '',
        error: '',
      );
}

/// Manages the 5 GHz Smartphone AP / Hotspot lifecycle and COMM_69 BLE announcement
/// to OpenMotorBridge (PCBA 01 GATT 0x45 -> USB 0x1D -> PCBA 05 U9 ESP32-C5 STA -> lwIP NAPT
/// -> 2.4 GHz Cockpit SoftAP for BMW Navigator / Garmin / SkylineOS), plus REQ-35 Smart-Docking
/// battery charging telemetry (GATT 0x3F).
class HotspotService extends ChangeNotifier {
  static const MethodChannel _channel = MethodChannel('bar.f0o.omb/hotspot');

  static const String prefAutoStartOnBle = 'omb_hotspot_auto_start';
  static const String prefPreferSystemHotspot = 'omb_hotspot_prefer_system';
  static const String prefSystemSsid = 'omb_hotspot_sys_ssid';
  static const String prefSystemPass = 'omb_hotspot_sys_pass';

  final BleBridgeService ble;
  final ProxyService proxy;

  bool _autoStartOnBle = true;
  bool _preferSystemHotspot = true; // True = 5 GHz System Tethering (OS NAT for Navi NAPT), False = Zero-Touch 5 GHz LocalOnlyHotspot + L5 Proxy
  String _configuredSsid = 'OMB-Phone-5G';
  String _configuredPass = 'openmotor2026';

  HotspotStatus _status = HotspotStatus.inactive();
  bool _wasBleConnected = false;
  bool _announcedToCurrentConn = false;
  bool? _lastChargingState;
  int? _lastBatteryPct;
  String _lastAnnouncedSummary = 'Noch nicht an OMB gesendet';
  Timer? _pollTimer;

  bool get autoStartOnBle => _autoStartOnBle;
  bool get preferSystemHotspot => _preferSystemHotspot;
  String get configuredSsid => _configuredSsid;
  String get configuredPass => _configuredPass;
  HotspotStatus get status => _status;
  String get lastAnnouncedSummary => _lastAnnouncedSummary;
  bool get isPhoneCharging => _lastChargingState ?? false;
  int get phoneBatteryPct => _lastBatteryPct ?? 100;

  HotspotService({required this.ble, required this.proxy}) {
    _loadPrefs();
    ble.addListener(_onBleChanged);
    _pollTimer = Timer.periodic(const Duration(seconds: 5), (_) => _periodicSync());
  }

  @override
  void dispose() {
    _pollTimer?.cancel();
    ble.removeListener(_onBleChanged);
    super.dispose();
  }

  Future<void> _loadPrefs() async {
    final prefs = await SharedPreferences.getInstance();
    _autoStartOnBle = prefs.getBool(prefAutoStartOnBle) ?? true;
    _preferSystemHotspot = prefs.getBool(prefPreferSystemHotspot) ?? true;
    _configuredSsid = prefs.getString(prefSystemSsid) ?? 'OMB-Phone-5G';
    _configuredPass = prefs.getString(prefSystemPass) ?? 'openmotor2026';
    await refreshStatus();
  }

  Future<void> saveConfig({
    bool? autoStartOnBle,
    bool? preferSystemHotspot,
    String? ssid,
    String? passphrase,
  }) async {
    final prefs = await SharedPreferences.getInstance();
    if (autoStartOnBle != null) {
      _autoStartOnBle = autoStartOnBle;
      await prefs.setBool(prefAutoStartOnBle, _autoStartOnBle);
    }
    if (preferSystemHotspot != null) {
      _preferSystemHotspot = preferSystemHotspot;
      await prefs.setBool(prefPreferSystemHotspot, _preferSystemHotspot);
    }
    if (ssid != null && ssid.trim().isNotEmpty) {
      _configuredSsid = ssid.trim();
      await prefs.setString(prefSystemSsid, _configuredSsid);
    }
    if (passphrase != null) {
      _configuredPass = passphrase;
      await prefs.setString(prefSystemPass, _configuredPass);
    }
    notifyListeners();

    if (ble.isConnected) {
      await announceCurrentHotspotToOmb();
    }
  }

  void _onBleChanged() {
    final nowConnected = ble.isConnected;
    if (nowConnected && !_wasBleConnected) {
      _wasBleConnected = true;
      _announcedToCurrentConn = false;
      _handleBleConnected();
    } else if (!nowConnected && _wasBleConnected) {
      _wasBleConnected = false;
      _announcedToCurrentConn = false;
      _handleBleDisconnected();
    }
  }

  Future<void> _handleBleConnected() async {
    if (_autoStartOnBle) {
      await startAutoHotspot();
    } else {
      await refreshStatus();
      await announceCurrentHotspotToOmb();
    }
    await syncBatteryChargingToOmb(force: true);
  }

  Future<void> _handleBleDisconnected() async {
    if (_autoStartOnBle && _status.active) {
      await stopHotspot();
    }
  }

  Future<void> _periodicSync() async {
    if (!ble.isConnected) return;

    final prevActive = _status.active;
    final prevSsid = _status.ssid;
    final prevCell = _status.hasCellularData;

    await refreshStatus();
    if (!_announcedToCurrentConn ||
        prevActive != _status.active ||
        prevSsid != _status.ssid ||
        prevCell != _status.hasCellularData) {
      await announceCurrentHotspotToOmb();
    }

    await syncBatteryChargingToOmb(force: false);
  }

  Future<void> startAutoHotspot() async {
    if (!Platform.isAndroid) {
      _status = HotspotStatus(
        active: true,
        mode: 'system_tether',
        ssid: _configuredSsid,
        passphrase: _configuredPass,
        band5Ghz: true,
        hasCellularData: true,
        gatewayIp: '172.20.10.1',
        error: '',
      );
      notifyListeners();
      await announceCurrentHotspotToOmb();
      return;
    }

    try {
      final res = await _channel.invokeMethod<Map<dynamic, dynamic>>('startAutoHotspot', {
        'preferSystemHotspot': _preferSystemHotspot,
        'ssid': _configuredSsid,
        'passphrase': _configuredPass,
      });
      _applyStatusMap(res);

      // If Zero-Touch LocalOnlyHotspot is running, ensure L5 Cellular Proxy is active on 0.0.0.0:8080
      if (_status.mode == 'local_only_5g' && !proxy.isRunning) {
        await proxy.startProxy();
      }
      await announceCurrentHotspotToOmb();
    } catch (e) {
      debugPrint('startAutoHotspot error: $e');
    }
  }

  Future<void> stopHotspot() async {
    if (ble.isConnected && _status.ssid.isNotEmpty) {
      await ble.announcePhoneHotspot(
        ssid: _status.ssid,
        passphrase: _status.passphrase,
        hotspotActive: false,
        hasCellularData: _status.hasCellularData,
      );
    }

    if (Platform.isAndroid) {
      try {
        await _channel.invokeMethod<bool>('stopHotspot');
      } catch (e) {
        debugPrint('stopHotspot error: $e');
      }
    }
    _status = HotspotStatus.inactive(_configuredSsid, _configuredPass);
    _lastAnnouncedSummary = 'Hotspot gestoppt (an OMB gemeldet)';
    notifyListeners();
  }

  Future<void> refreshStatus() async {
    if (!Platform.isAndroid) return;
    try {
      final res = await _channel.invokeMethod<Map<dynamic, dynamic>>('getHotspotStatus', {
        'ssid': _configuredSsid,
        'passphrase': _configuredPass,
      });
      _applyStatusMap(res);
    } catch (_) {}
  }

  Future<void> openTetheringSettings() async {
    if (!Platform.isAndroid) return;
    try {
      await _channel.invokeMethod<bool>('openTetheringSettings');
    } catch (_) {}
  }

  Future<bool> announceCurrentHotspotToOmb() async {
    if (!ble.isConnected) return false;
    final ssid = _status.ssid.isNotEmpty ? _status.ssid : _configuredSsid;
    final pass = _status.passphrase.isNotEmpty ? _status.passphrase : _configuredPass;
    if (ssid.isEmpty) return false;

    final ok = await ble.announcePhoneHotspot(
      ssid: ssid,
      passphrase: pass,
      hotspotActive: _status.active,
      hasCellularData: _status.hasCellularData,
    );
    if (ok) {
      _announcedToCurrentConn = true;
      _lastAnnouncedSummary =
          'BLE 0x45 -> C5: "$ssid" (${_status.active ? "AKTIV" : "INAKTIV"}, ${_status.hasCellularData ? "Mobilfunk OK" : "Kein Netz"})';
      notifyListeners();
    }
    return ok;
  }

  Future<void> syncBatteryChargingToOmb({bool force = false}) async {
    if (!Platform.isAndroid || !ble.isConnected) return;
    try {
      final res = await _channel.invokeMethod<Map<dynamic, dynamic>>('getBatteryChargingState');
      if (res == null) return;
      final charging = res['isCharging'] as bool? ?? false;
      final pct = (res['batteryPct'] as num? ?? 100).toInt().clamp(0, 100);
      if (force || charging != _lastChargingState || pct != _lastBatteryPct) {
        _lastChargingState = charging;
        _lastBatteryPct = pct;
        await ble.sendSmartDockChargingState(isCharging: charging, batteryPct: pct);
        notifyListeners();
      }
    } catch (_) {}
  }

  void _applyStatusMap(Map<dynamic, dynamic>? map) {
    if (map == null) return;
    _status = HotspotStatus(
      active: map['active'] as bool? ?? false,
      mode: map['mode'] as String? ?? 'inactive',
      ssid: map['ssid'] as String? ?? _configuredSsid,
      passphrase: map['passphrase'] as String? ?? _configuredPass,
      band5Ghz: map['band5Ghz'] as bool? ?? false,
      hasCellularData: map['hasCellularData'] as bool? ?? false,
      gatewayIp: map['gatewayIp'] as String? ?? '',
      error: map['error'] as String? ?? '',
    );
    notifyListeners();
  }
}
