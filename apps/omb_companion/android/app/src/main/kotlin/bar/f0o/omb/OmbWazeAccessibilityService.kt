package bar.f0o.omb

import android.accessibilityservice.AccessibilityService
import android.content.Context
import android.content.Intent
import android.net.Uri
import android.os.Handler
import android.os.Looper
import android.provider.Settings
import android.util.Log
import android.view.accessibility.AccessibilityEvent
import android.view.accessibility.AccessibilityNodeInfo

/**
 * OpenMotorBridge Waze "Auto-Klick" Accessibility Service (REQ-36 / Ch 01 §6.2)
 *
 * Triggered strictly on explicit OMB V2X DENM hazard events or >0.6 g emergency
 * braking while the user has explicitly enabled the service in Android Accessibility
 * settings. Keeps both hands on the handlebars while reporting road hazards to Waze.
 */
class OmbWazeAccessibilityService : AccessibilityService() {

    companion object {
        private const val TAG = "OmbWazeAutoClick"
        const val WAZE_PACKAGE = "com.waze"
        private const val COOLDOWN_MS = 30_000L
        private const val ARMED_TIMEOUT_MS = 10_000L

        @Volatile
        var instance: OmbWazeAccessibilityService? = null

        @Volatile
        private var pendingHazardType: String? = null

        @Volatile
        private var armedTimestampMs: Long = 0L

        @Volatile
        private var lastCompletedReportMs: Long = 0L

        @Volatile
        private var currentStep: Int = 0 // 0=idle, 1=tap report button, 2=tap hazard category, 3=tap send

        fun isServiceRunning(): Boolean = instance != null

        fun isWazeInstalled(context: Context): Boolean {
            return try {
                context.packageManager.getLaunchIntentForPackage(WAZE_PACKAGE) != null
            } catch (_: Exception) {
                false
            }
        }

        fun openAccessibilitySettings(context: Context) {
            val intent = Intent(Settings.ACTION_ACCESSIBILITY_SETTINGS).apply {
                addFlags(Intent.FLAG_ACTIVITY_NEW_TASK)
            }
            context.startActivity(intent)
        }

        /**
         * Arms the Waze Auto-Click workflow for a hazard category:
         * "hazard", "accident", "police", "traffic", "roadwork"
         */
        fun triggerHazardReport(context: Context, hazardType: String): Boolean {
            val now = System.currentTimeMillis()
            if (now - lastCompletedReportMs < COOLDOWN_MS) {
                Log.i(TAG, "Waze Auto-Click suppressed by 30s anti-spam cooldown")
                return false
            }

            pendingHazardType = hazardType.lowercase()
            armedTimestampMs = now
            currentStep = 1

            // Bring Waze to foreground if installed
            val launchIntent = context.packageManager.getLaunchIntentForPackage(WAZE_PACKAGE)
                ?: Intent(Intent.ACTION_VIEW, Uri.parse("https://waze.com/ul"))
            launchIntent.addFlags(Intent.FLAG_ACTIVITY_NEW_TASK or Intent.FLAG_ACTIVITY_SINGLE_TOP)
            try {
                context.startActivity(launchIntent)
            } catch (e: Exception) {
                Log.w(TAG, "Unable to launch Waze: ${e.message}")
                currentStep = 0
                pendingHazardType = null
                return false
            }

            instance?.scheduleStepExecution()
            Log.i(TAG, "Armed Waze Auto-Click for hazard='$hazardType'")
            return true
        }
    }

    private val handler = Handler(Looper.getMainLooper())

    override fun onServiceConnected() {
        super.onServiceConnected()
        instance = this
        Log.i(TAG, "OmbWazeAccessibilityService connected")
    }

    override fun onDestroy() {
        if (instance === this) instance = null
        super.onDestroy()
    }

    override fun onInterrupt() {
        currentStep = 0
        pendingHazardType = null
    }

    override fun onAccessibilityEvent(event: AccessibilityEvent?) {
        if (event == null || currentStep == 0) return
        if (event.packageName?.toString() != WAZE_PACKAGE) return
        scheduleStepExecution()
    }

    fun scheduleStepExecution() {
        handler.postDelayed({ executeCurrentStep() }, 450L)
    }

    private fun executeCurrentStep() {
        val hazard = pendingHazardType ?: return
        val now = System.currentTimeMillis()
        if (now - armedTimestampMs > ARMED_TIMEOUT_MS) {
            Log.w(TAG, "Waze Auto-Click timed out after 10s -> disarming")
            currentStep = 0
            pendingHazardType = null
            return
        }

        val root = rootInActiveWindow ?: return
        try {
            when (currentStep) {
                1 -> {
                    val reportKeywords = listOf("report", "melden", "reports")
                    if (findAndClick(root, reportKeywords)) {
                        Log.i(TAG, "Step 1: Clicked Waze Report button")
                        currentStep = 2
                        scheduleStepExecution()
                    }
                }
                2 -> {
                    val categoryKeywords = when (hazard) {
                        "accident" -> listOf("accident", "crash", "unfall")
                        "police" -> listOf("police", "polizei")
                        "traffic" -> listOf("traffic", "stau")
                        "roadwork" -> listOf("construction", "roadwork", "baustelle")
                        else -> listOf("hazard", "gefahr", "warning")
                    }
                    if (findAndClick(root, categoryKeywords)) {
                        Log.i(TAG, "Step 2: Selected Waze category '$hazard'")
                        currentStep = 3
                        scheduleStepExecution()
                    }
                }
                3 -> {
                    val sendKeywords = listOf("send", "senden", "later", "confirm")
                    if (findAndClick(root, sendKeywords)) {
                        Log.i(TAG, "Step 3: Confirmed Waze report '$hazard'")
                        lastCompletedReportMs = System.currentTimeMillis()
                        currentStep = 0
                        pendingHazardType = null
                    }
                }
            }
        } finally {
            root.recycle()
        }
    }

    private fun findAndClick(node: AccessibilityNodeInfo, keywords: List<String>): Boolean {
        val text = node.text?.toString()?.lowercase() ?: ""
        val desc = node.contentDescription?.toString()?.lowercase() ?: ""
        val viewId = node.viewIdResourceName?.lowercase() ?: ""

        val matches = keywords.any { kw -> text.contains(kw) || desc.contains(kw) || viewId.contains(kw) }
        if (matches) {
            var clickable: AccessibilityNodeInfo? = node
            while (clickable != null && !clickable.isClickable) {
                clickable = clickable.parent
            }
            if (clickable != null && clickable.performAction(AccessibilityNodeInfo.ACTION_CLICK)) {
                return true
            }
        }

        for (i in 0 until node.childCount) {
            val child = node.getChild(i) ?: continue
            val clicked = findAndClick(child, keywords)
            child.recycle()
            if (clicked) return true
        }
        return false
    }
}
