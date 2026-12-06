package bar.f0o.omb

import android.content.Intent
import android.content.IntentFilter
import android.net.Uri
import android.os.BatteryManager
import android.os.Build
import androidx.core.content.FileProvider
import io.flutter.embedding.android.FlutterActivity
import io.flutter.embedding.engine.FlutterEngine
import io.flutter.plugin.common.MethodChannel
import java.io.File

class MainActivity : FlutterActivity() {

    private val PROXY_CHANNEL = "bar.f0o.omb/proxy"
    private val HOTSPOT_CHANNEL = "bar.f0o.omb/hotspot"
    private val WAZE_CHANNEL = "bar.f0o.omb/waze"
    private val UPDATER_CHANNEL = "bar.f0o.omb/updater"

    private var hotspotManager: OmbHotspotManager? = null

    override fun configureFlutterEngine(flutterEngine: FlutterEngine) {
        super.configureFlutterEngine(flutterEngine)

        if (hotspotManager == null) {
            hotspotManager = OmbHotspotManager(applicationContext)
        }

        // 1. Proxy Control Channel
        MethodChannel(flutterEngine.dartExecutor.binaryMessenger, PROXY_CHANNEL).setMethodCallHandler { call, result ->
            when (call.method) {
                "startProxy" -> {
                    val port = call.argument<Int>("port") ?: 8080
                    OmbForegroundService.startService(applicationContext, port)
                    result.success(true)
                }
                "stopProxy" -> {
                    OmbForegroundService.stopService(applicationContext)
                    result.success(true)
                }
                "getProxyStatus" -> {
                    val status = mapOf(
                        "running" to OmbCellularProxyServer.isRunning.get(),
                        "boundToCellular" to OmbCellularProxyServer.boundToCellular.get(),
                        "bytesRx" to OmbCellularProxyServer.totalBytesRx.get(),
                        "bytesTx" to OmbCellularProxyServer.totalBytesTx.get(),
                        "activeConnections" to OmbCellularProxyServer.activeConnections
                    )
                    result.success(status)
                }
                else -> result.notImplemented()
            }
        }

        // 2. 5 GHz Hotspot & Smart-Docking Battery Telemetry Channel (COMM_69 / REQ-35)
        MethodChannel(flutterEngine.dartExecutor.binaryMessenger, HOTSPOT_CHANNEL).setMethodCallHandler { call, result ->
            val mgr = hotspotManager!!
            when (call.method) {
                "startAutoHotspot" -> {
                    val preferSystem = call.argument<Boolean>("preferSystemHotspot") ?: true
                    val ssid = call.argument<String>("ssid") ?: ""
                    val pass = call.argument<String>("passphrase") ?: ""
                    mgr.startAutoHotspot(preferSystem, ssid, pass) { statusMap ->
                        result.success(statusMap)
                    }
                }
                "stopHotspot" -> {
                    mgr.stopHotspot()
                    result.success(true)
                }
                "getHotspotStatus" -> {
                    val ssid = call.argument<String>("ssid") ?: ""
                    val pass = call.argument<String>("passphrase") ?: ""
                    result.success(mgr.buildStatusMap(ssid, pass))
                }
                "openTetheringSettings" -> {
                    mgr.openTetheringSettings()
                    result.success(true)
                }
                "getBatteryChargingState" -> {
                    val batteryIntent = applicationContext.registerReceiver(null, IntentFilter(Intent.ACTION_BATTERY_CHANGED))
                    val status = batteryIntent?.getIntExtra(BatteryManager.EXTRA_STATUS, -1) ?: -1
                    val plugged = batteryIntent?.getIntExtra(BatteryManager.EXTRA_PLUGGED, 0) ?: 0
                    val level = batteryIntent?.getIntExtra(BatteryManager.EXTRA_LEVEL, -1) ?: -1
                    val scale = batteryIntent?.getIntExtra(BatteryManager.EXTRA_SCALE, 100) ?: 100
                    val pct = if (level >= 0 && scale > 0) ((level * 100) / scale).coerceIn(0, 100) else 100
                    val isCharging = plugged != 0 ||
                        status == BatteryManager.BATTERY_STATUS_CHARGING ||
                        status == BatteryManager.BATTERY_STATUS_FULL
                    result.success(mapOf("isCharging" to isCharging, "batteryPct" to pct))
                }
                else -> result.notImplemented()
            }
        }

        // 3. Waze Broadcast Bridge Channel (REQ-36 / Ch 01 §6.2 — Play-Protect clean)
        MethodChannel(flutterEngine.dartExecutor.binaryMessenger, WAZE_CHANNEL).setMethodCallHandler { call, result ->
            when (call.method) {
                "triggerWazeReport" -> {
                    val hazard = call.argument<String>("hazardType") ?: "hazard"
                    val lat = call.argument<Double>("latitude") ?: 0.0
                    val lon = call.argument<Double>("longitude") ?: 0.0
                    val causeCode = call.argument<Int>("causeCode") ?: 0
                    val msgType = call.argument<String>("msgType") ?: "DENM"
                    val launchWaze = call.argument<Boolean>("launchWaze") ?: false
                    val bypassCooldown = call.argument<Boolean>("bypassCooldown") ?: false
                    val ok = OmbWazeBroadcastBridge.sendHazardReportBroadcast(
                        context = applicationContext,
                        hazardType = hazard,
                        latitude = lat,
                        longitude = lon,
                        causeCode = causeCode,
                        msgType = msgType,
                        launchWazeApp = launchWaze,
                        bypassCooldown = bypassCooldown,
                    )
                    result.success(ok)
                }
                "isWazeInstalled" -> {
                    result.success(OmbWazeBroadcastBridge.isWazeInstalled(applicationContext))
                }
                "openWaze" -> {
                    result.success(OmbWazeBroadcastBridge.launchWaze(applicationContext))
                }
                else -> result.notImplemented()
            }
        }

        // 4. In-App APK Self-Updater Channel
        MethodChannel(flutterEngine.dartExecutor.binaryMessenger, UPDATER_CHANNEL).setMethodCallHandler { call, result ->
            when (call.method) {
                "installApk" -> {
                    val filePath = call.argument<String>("filePath")
                    if (filePath == null) {
                        result.error("INVALID_PATH", "File path cannot be null", null)
                        return@setMethodCallHandler
                    }
                    try {
                        val file = File(filePath)
                        if (!file.exists()) {
                            result.error("FILE_NOT_FOUND", "APK file does not exist at $filePath", null)
                            return@setMethodCallHandler
                        }

                        val intent = Intent(Intent.ACTION_VIEW).apply {
                            val uri: Uri = if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.N) {
                                FileProvider.getUriForFile(
                                    applicationContext,
                                    "${applicationContext.packageName}.fileProvider",
                                    file
                                )
                            } else {
                                Uri.fromFile(file)
                            }
                            setDataAndType(uri, "application/vnd.android.package-archive")
                            flags = Intent.FLAG_ACTIVITY_NEW_TASK or Intent.FLAG_GRANT_READ_URI_PERMISSION
                        }
                        startActivity(intent)
                        result.success(true)
                    } catch (e: Exception) {
                        result.error("INSTALL_ERROR", e.message, null)
                    }
                }
                else -> result.notImplemented()
            }
        }
    }

    override fun onDestroy() {
        hotspotManager?.stopHotspot()
        super.onDestroy()
    }
}
