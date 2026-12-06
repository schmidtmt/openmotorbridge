package bar.f0o.omb

import android.content.Context
import android.content.Intent
import android.util.Log

/**
 * OpenMotorBridge Waze Broadcast Bridge (REQ-36 / Ch 01 §6.2)
 *
 * Intentionally does NOT declare BIND_ACCESSIBILITY_SERVICE inside the main
 * bar.f0o.omb APK (which triggers Google Play Protect Enhanced Fraud Protection
 * hard-blocks on sideloaded / self-updating APKs).
 *
 * Instead, dispatches an explicit Android Broadcast Intent
 * ("bar.f0o.omb.ACTION_WAZE_REPORT") carrying the hazard category and GPS
 * coordinates so Play-Store-trusted automation tools (Tasker + AutoInput,
 * MacroDroid) or an optional standalone helper APK can perform the UI tap
 * inside Waze without compromising main-app installability or OTA updates.
 */
object OmbWazeBroadcastBridge {
    private const val TAG = "OmbWazeBridge"
    const val WAZE_PACKAGE = "com.waze"
    const val ACTION_WAZE_REPORT = "bar.f0o.omb.ACTION_WAZE_REPORT"

    const val EXTRA_HAZARD_TYPE = "hazard_type"
    const val EXTRA_LATITUDE = "latitude"
    const val EXTRA_LONGITUDE = "longitude"
    const val EXTRA_CAUSE_CODE = "cause_code"
    const val EXTRA_MSG_TYPE = "msg_type"
    const val EXTRA_TIMESTAMP_MS = "timestamp_ms"

    private const val COOLDOWN_MS = 30_000L

    @Volatile
    private var lastBroadcastMs: Long = 0L

    fun isWazeInstalled(context: Context): Boolean {
        return try {
            context.packageManager.getLaunchIntentForPackage(WAZE_PACKAGE) != null
        } catch (_: Exception) {
            false
        }
    }

    fun launchWaze(context: Context): Boolean {
        return try {
            val launchIntent = context.packageManager.getLaunchIntentForPackage(WAZE_PACKAGE)
                ?: return false
            launchIntent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK or Intent.FLAG_ACTIVITY_SINGLE_TOP)
            context.startActivity(launchIntent)
            true
        } catch (e: Exception) {
            Log.w(TAG, "Unable to launch Waze: ${e.message}")
            false
        }
    }

    /**
     * Broadcasts ACTION_WAZE_REPORT to automation receivers (Tasker, MacroDroid,
     * or optional helper plugin). Optionally launches Waze to foreground if
     * explicitly requested.
     */
    fun sendHazardReportBroadcast(
        context: Context,
        hazardType: String,
        latitude: Double = 0.0,
        longitude: Double = 0.0,
        causeCode: Int = 0,
        msgType: String = "DENM",
        launchWazeApp: Boolean = false,
        bypassCooldown: Boolean = false,
    ): Boolean {
        val now = System.currentTimeMillis()
        if (!bypassCooldown && (now - lastBroadcastMs) < COOLDOWN_MS) {
            Log.i(TAG, "Waze broadcast suppressed by 30s anti-spam cooldown")
            return false
        }

        val normalizedHazard = hazardType.lowercase().ifBlank { "hazard" }
        val broadcastIntent = Intent(ACTION_WAZE_REPORT).apply {
            putExtra(EXTRA_HAZARD_TYPE, normalizedHazard)
            putExtra(EXTRA_LATITUDE, latitude)
            putExtra(EXTRA_LONGITUDE, longitude)
            putExtra(EXTRA_CAUSE_CODE, causeCode)
            putExtra(EXTRA_MSG_TYPE, msgType)
            putExtra(EXTRA_TIMESTAMP_MS, now)
            addFlags(Intent.FLAG_INCLUDE_STOPPED_PACKAGES)
        }

        return try {
            context.sendBroadcast(broadcastIntent)
            if (!bypassCooldown) {
                lastBroadcastMs = now
            }
            Log.i(
                TAG,
                "Dispatched $ACTION_WAZE_REPORT hazard=$normalizedHazard lat=$latitude lon=$longitude cause=$causeCode"
            )
            if (launchWazeApp) {
                launchWaze(context)
            }
            true
        } catch (e: Exception) {
            Log.e(TAG, "Failed to dispatch Waze broadcast: ${e.message}")
            false
        }
    }
}
