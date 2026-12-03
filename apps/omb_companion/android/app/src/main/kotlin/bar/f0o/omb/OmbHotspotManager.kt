package bar.f0o.omb

import android.annotation.SuppressLint
import android.content.Context
import android.content.Intent
import android.net.ConnectivityManager
import android.net.NetworkCapabilities
import android.net.wifi.WifiManager
import android.os.Build
import android.os.Handler
import android.os.Looper
import android.provider.Settings
import android.util.Log
import java.net.NetworkInterface

/**
 * OpenMotorBridge Android 5 GHz Hotspot & Tethering Manager (COMM_69)
 *
 * Supports two root-free operating modes for supplying the PCBA 05 Front Node
 * (U9 ESP32-C5 5 GHz STA -> U1 ESP32-S31 lwIP NAPT -> 2.4 GHz Cockpit SoftAP):
 *
 *  1. System 5 GHz Tethering Hotspot (preferred for full Navi NAPT internet):
 *     Detects active Android Wi-Fi Hotspot (WIFI_AP_STATE_ENABLED / ap0/swlan0),
 *     emits Tasker/Modes&Routines broadcasts on BLE connect/disconnect, and
 *     pushes the configured SSID/passphrase + live cellular status over BLE (0x45).
 *
 *  2. Zero-Touch 5 GHz Local-Only Hotspot (fallback without user clicks/root):
 *     Starts WifiManager.startLocalOnlyHotspot() (5 GHz band requested on API 33+),
 *     reads dynamic SSID & WPA2 passphrase directly from SoftApConfiguration,
 *     and announces them immediately over BLE (0x45) alongside OmbCellularProxyServer.
 */
class OmbHotspotManager(private val context: Context) {

    companion object {
        private const val TAG = "OmbHotspotMgr"
        const val ACTION_REQUEST_HOTSPOT_ON = "bar.f0o.omb.ACTION_REQUEST_HOTSPOT_ON"
        const val ACTION_REQUEST_HOTSPOT_OFF = "bar.f0o.omb.ACTION_REQUEST_HOTSPOT_OFF"
        private const val WIFI_AP_STATE_ENABLED = 13
    }

    private val wifiManager = context.applicationContext.getSystemService(Context.WIFI_SERVICE) as WifiManager
    private val mainHandler = Handler(Looper.getMainLooper())

    private var localReservation: WifiManager.LocalOnlyHotspotReservation? = null
    private var localSsid: String = ""
    private var localPassphrase: String = ""
    private var localBand5Ghz: Boolean = false
    private var lastError: String = ""

    fun hasCellularInternet(): Boolean {
        val cm = context.getSystemService(Context.CONNECTIVITY_SERVICE) as? ConnectivityManager ?: return false
        val networks = cm.allNetworks
        for (net in networks) {
            val caps = cm.getNetworkCapabilities(net) ?: continue
            if (caps.hasTransport(NetworkCapabilities.TRANSPORT_CELLULAR) &&
                caps.hasCapability(NetworkCapabilities.NET_CAPABILITY_INTERNET)
            ) {
                return true
            }
        }
        return false
    }

    fun isSystemTetheringHotspotActive(): Boolean {
        // 1. Check WifiManager hidden getWifiApState() safely via reflection
        try {
            val method = wifiManager.javaClass.getDeclaredMethod("getWifiApState")
            method.isAccessible = true
            val state = method.invoke(wifiManager) as? Int ?: 0
            if (state == WIFI_AP_STATE_ENABLED) return true
        } catch (_: Exception) {
        }

        // 2. Fallback: inspect active tether network interfaces (ap0, swlan0, wlan1, wlan2)
        try {
            val ifaces = NetworkInterface.getNetworkInterfaces()
            while (ifaces != null && ifaces.hasMoreElements()) {
                val nif = ifaces.nextElement()
                val name = nif.name.lowercase()
                if (nif.isUp && !nif.isLoopback &&
                    (name.startsWith("ap") || name.startsWith("swlan") || name == "wlan1" || name == "wlan2")
                ) {
                    if (nif.inetAddresses.hasMoreElements()) {
                        return true
                    }
                }
            }
        } catch (_: Exception) {
        }
        return false
    }

    fun getApGatewayIp(): String {
        try {
            val ifaces = NetworkInterface.getNetworkInterfaces()
            while (ifaces != null && ifaces.hasMoreElements()) {
                val nif = ifaces.nextElement()
                val name = nif.name.lowercase()
                if (nif.isUp && !nif.isLoopback &&
                    (name.startsWith("ap") || name.startsWith("swlan") || name == "wlan1" || name == "wlan2")
                ) {
                    val addrs = nif.inetAddresses
                    while (addrs.hasMoreElements()) {
                        val addr = addrs.nextElement()
                        val host = addr.hostAddress ?: continue
                        if (!host.contains(':')) return host
                    }
                }
            }
        } catch (_: Exception) {
        }
        return ""
    }

    fun requestSystemHotspotBroadcast(enable: Boolean) {
        val intent = Intent(if (enable) ACTION_REQUEST_HOTSPOT_ON else ACTION_REQUEST_HOTSPOT_OFF).apply {
            putExtra("source", "OpenMotorBridge")
            putExtra("prefer_5ghz", true)
        }
        context.sendBroadcast(intent)
        Log.i(TAG, "Sent system hotspot automation broadcast: ${intent.action}")
    }

    @SuppressLint("MissingPermission")
    fun startAutoHotspot(
        preferSystemHotspot: Boolean,
        configuredSsid: String,
        configuredPass: String,
        callback: (Map<String, Any>) -> Unit
    ) {
        lastError = ""

        // Always notify external automation engines (Samsung Modes & Routines / Tasker / Automate)
        requestSystemHotspotBroadcast(true)

        // Case 1: Real 5 GHz System Tethering Hotspot is already running -> announce immediately!
        if (isSystemTetheringHotspotActive()) {
            Log.i(TAG, "System Wi-Fi Tethering Hotspot already active -> announcing '$configuredSsid'")
            callback(buildStatusMap(configuredSsid, configuredPass))
            return
        }

        // Case 2: User explicitly chose system-hotspot-only mode (full OS NAT for Cockpit Navi)
        if (preferSystemHotspot) {
            Log.i(TAG, "System-Hotspot mode active; awaiting user/routine tether activation for '$configuredSsid'")
            callback(buildStatusMap(configuredSsid, configuredPass))
            return
        }

        // Case 3: Zero-Touch 5 GHz Local-Only Hotspot (official public Android API, zero root)
        if (localReservation != null) {
            callback(buildStatusMap(configuredSsid, configuredPass))
            return
        }

        if (Build.VERSION.SDK_INT < Build.VERSION_CODES.O) {
            lastError = "Android 8.0+ erforderlich für LocalOnlyHotspot"
            callback(buildStatusMap(configuredSsid, configuredPass))
            return
        }

        val hotspotCb = object : WifiManager.LocalOnlyHotspotCallback() {
            override fun onStarted(reservation: WifiManager.LocalOnlyHotspotReservation?) {
                super.onStarted(reservation)
                localReservation = reservation
                extractLocalHotspotCredentials(reservation)
                Log.i(TAG, "LocalOnlyHotspot started: SSID='$localSsid' band5Ghz=$localBand5Ghz")
                mainHandler.post { callback(buildStatusMap(configuredSsid, configuredPass)) }
            }

            override fun onStopped() {
                super.onStopped()
                localReservation = null
                localSsid = ""
                localPassphrase = ""
                Log.i(TAG, "LocalOnlyHotspot stopped by system")
            }

            override fun onFailed(reason: Int) {
                super.onFailed(reason)
                localReservation = null
                lastError = "LocalOnlyHotspot fehlgeschlagen (Code $reason)"
                Log.w(TAG, lastError)
                mainHandler.post { callback(buildStatusMap(configuredSsid, configuredPass)) }
            }
        }

        try {
            wifiManager.startLocalOnlyHotspot(hotspotCb, mainHandler)
        } catch (e: SecurityException) {
            lastError = "Berechtigung fehlt (Standort / Geräte in der Nähe): ${e.message}"
            Log.e(TAG, lastError, e)
            callback(buildStatusMap(configuredSsid, configuredPass))
        } catch (e: Exception) {
            lastError = "Hotspot-Startfehler: ${e.message}"
            Log.e(TAG, lastError, e)
            callback(buildStatusMap(configuredSsid, configuredPass))
        }
    }

    @Suppress("DEPRECATION")
    private fun extractLocalHotspotCredentials(reservation: WifiManager.LocalOnlyHotspotReservation?) {
        if (reservation == null) return
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R) {
            val cfg = reservation.softApConfiguration
            localSsid = cfg.ssid ?: ""
            localPassphrase = cfg.passphrase ?: ""
            localBand5Ghz = wifiManager.is5GHzBandSupported
        } else {
            val cfg = reservation.wifiConfiguration
            localSsid = cfg?.SSID?.trim('"') ?: ""
            localPassphrase = cfg?.preSharedKey?.trim('"') ?: ""
            localBand5Ghz = wifiManager.is5GHzBandSupported
        }
    }

    fun stopHotspot() {
        try {
            localReservation?.close()
        } catch (_: Exception) {
        }
        localReservation = null
        localSsid = ""
        localPassphrase = ""
        localBand5Ghz = false
        requestSystemHotspotBroadcast(false)
        Log.i(TAG, "Hotspot stopped")
    }

    fun openTetheringSettings() {
        val intents = listOf(
            Intent().setClassName("com.android.settings", "com.android.settings.TetherSettings"),
            Intent(Settings.ACTION_WIRELESS_SETTINGS)
        )
        for (intent in intents) {
            try {
                intent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
                context.startActivity(intent)
                return
            } catch (_: Exception) {
            }
        }
    }

    fun buildStatusMap(configuredSsid: String = "", configuredPass: String = ""): Map<String, Any> {
        val sysActive = isSystemTetheringHotspotActive()
        val localActive = localReservation != null && localSsid.isNotEmpty()
        val active = sysActive || localActive
        val mode = when {
            sysActive -> "system_tether"
            localActive -> "local_only_5g"
            else -> "inactive"
        }
        val effectiveSsid = when {
            localActive -> localSsid
            sysActive -> configuredSsid
            else -> configuredSsid
        }
        val effectivePass = when {
            localActive -> localPassphrase
            sysActive -> configuredPass
            else -> configuredPass
        }

        return mapOf(
            "active" to active,
            "mode" to mode,
            "ssid" to effectiveSsid,
            "passphrase" to effectivePass,
            "band5Ghz" to (localBand5Ghz || sysActive),
            "hasCellularData" to hasCellularInternet(),
            "gatewayIp" to getApGatewayIp(),
            "error" to lastError
        )
    }
}
