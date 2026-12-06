import 'package:flutter/material.dart';
import 'services/assistnow_service.dart';
import 'services/ble_bridge_service.dart';
import 'services/firmware_service.dart';
import 'services/hotspot_service.dart';
import 'services/identity_service.dart';
import 'services/omm_intercom_service.dart';
import 'services/proxy_service.dart';
import 'services/update_service.dart';
import 'services/v2x_swarm_service.dart';

void main() {
  WidgetsFlutterBinding.ensureInitialized();
  runApp(const OmbCompanionApp());
}

class OmbCompanionApp extends StatelessWidget {
  const OmbCompanionApp({super.key});

  @override
  Widget build(BuildContext context) {
    return MaterialApp(
      title: 'OpenMotorBridge Companion',
      debugShowCheckedModeBanner: false,
      theme: ThemeData(
        brightness: Brightness.dark,
        scaffoldBackgroundColor: const Color(0xFF0B0F19),
        primaryColor: const Color(0xFF00F2FE),
        colorScheme: const ColorScheme.dark(
          primary: Color(0xFF00F2FE),
          secondary: Color(0xFFFF6B00),
          surface: Color(0xFF131B2E),
        ),
        cardTheme: CardThemeData(
          color: const Color(0xFF131B2E).withValues(alpha: 0.85),
          elevation: 0,
          shape: RoundedRectangleBorder(
            borderRadius: BorderRadius.circular(16),
            side: BorderSide(color: Colors.white.withValues(alpha: 0.08)),
          ),
        ),
        useMaterial3: true,
      ),
      home: const MainNavigationScreen(),
    );
  }
}

class MainNavigationScreen extends StatefulWidget {
  const MainNavigationScreen({super.key});

  @override
  State<MainNavigationScreen> createState() => _MainNavigationScreenState();
}

class _MainNavigationScreenState extends State<MainNavigationScreen> {
  int _currentIndex = 0;

  final UpdateService _updateService = UpdateService();
  final ProxyService _proxyService = ProxyService();
  final BleBridgeService _bleService = BleBridgeService();
  final AssistNowService _assistNowService = AssistNowService();
  final FirmwareService _firmwareService = FirmwareService();
  final IdentityService _identityService = IdentityService();
  final OmmIntercomService _ommService = OmmIntercomService();
  final V2xSwarmService _v2xService = V2xSwarmService();
  late final HotspotService _hotspotService;

  @override
  void initState() {
    super.initState();
    _hotspotService = HotspotService(ble: _bleService, proxy: _proxyService);
    // Auto-check for updates silently on app startup
    WidgetsBinding.instance.addPostFrameCallback((_) {
      _updateService.checkForUpdate();
    });
  }

  @override
  void dispose() {
    _hotspotService.dispose();
    _v2xService.dispose();
    _proxyService.dispose();
    _bleService.dispose();
    _firmwareService.dispose();
    _identityService.dispose();
    _ommService.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    final screens = [
      CockpitScreen(
        ble: _bleService,
        assistNow: _assistNowService,
        proxy: _proxyService,
        identity: _identityService,
        omm: _ommService,
        onNavigateToIdentity: () => setState(() => _currentIndex = 1),
      ),
      IdentityScreen(identity: _identityService, ble: _bleService),
      ProxyScreen(
        proxy: _proxyService,
        hotspot: _hotspotService,
        v2x: _v2xService,
        ble: _bleService,
      ),
      FirmwareScreen(firmware: _firmwareService, ble: _bleService),
      UpdateScreen(updater: _updateService),
    ];

    return Scaffold(
      appBar: AppBar(
        backgroundColor: const Color(0xFF0B0F19).withValues(alpha: 0.9),
        elevation: 0,
        title: Row(
          children: [
            ClipRRect(
              borderRadius: BorderRadius.circular(8),
              child: Image.asset(
                'assets/images/logo.jpg',
                width: 32,
                height: 32,
                fit: BoxFit.cover,
                errorBuilder: (_, _, _) => const Icon(Icons.two_wheeler, color: Color(0xFF00F2FE), size: 24),
              ),
            ),
            const SizedBox(width: 12),
            const Text(
              'OpenMotorBridge',
              style: TextStyle(fontWeight: FontWeight.bold, fontSize: 18, letterSpacing: 0.5),
            ),
          ],
        ),
        actions: [
          // Live BLE status chip
          ListenableBuilder(
            listenable: _bleService,
            builder: (context, _) {
              final connected = _bleService.isConnected;
              return Container(
                margin: const EdgeInsets.only(right: 16),
                padding: const EdgeInsets.symmetric(horizontal: 10, vertical: 5),
                decoration: BoxDecoration(
                  color: (connected ? const Color(0xFF00E676) : Colors.orangeAccent).withValues(alpha: 0.15),
                  borderRadius: BorderRadius.circular(20),
                  border: Border.all(
                    color: (connected ? const Color(0xFF00E676) : Colors.orangeAccent).withValues(alpha: 0.4),
                  ),
                ),
                child: Row(
                  mainAxisSize: MainAxisSize.min,
                  children: [
                    Icon(
                      connected ? Icons.bluetooth_connected : Icons.bluetooth_searching,
                      size: 14,
                      color: connected ? const Color(0xFF00E676) : Colors.orangeAccent,
                    ),
                    const SizedBox(width: 6),
                    Text(
                      connected ? 'ONLINE' : 'SCAN',
                      style: TextStyle(
                        fontSize: 11,
                        fontWeight: FontWeight.bold,
                        color: connected ? const Color(0xFF00E676) : Colors.orangeAccent,
                      ),
                    ),
                  ],
                ),
              );
            },
          ),
        ],
      ),
      body: screens[_currentIndex],
      bottomNavigationBar: NavigationBar(
        selectedIndex: _currentIndex,
        backgroundColor: const Color(0xFF0E1422),
        indicatorColor: const Color(0xFF00F2FE).withValues(alpha: 0.2),
        onDestinationSelected: (idx) => setState(() => _currentIndex = idx),
        destinations: const [
          NavigationDestination(
            icon: Icon(Icons.speed),
            selectedIcon: Icon(Icons.speed, color: Color(0xFF00F2FE)),
            label: 'Cockpit',
          ),
          NavigationDestination(
            icon: Icon(Icons.badge_outlined),
            selectedIcon: Icon(Icons.badge, color: Color(0xFF00F2FE)),
            label: 'Identität',
          ),
          NavigationDestination(
            icon: Icon(Icons.cell_tower),
            selectedIcon: Icon(Icons.cell_tower, color: Color(0xFF00F2FE)),
            label: 'Uplink & V2X',
          ),
          NavigationDestination(
            icon: Icon(Icons.memory),
            selectedIcon: Icon(Icons.memory, color: Color(0xFF00F2FE)),
            label: 'Firmware-OTA',
          ),
          NavigationDestination(
            icon: Icon(Icons.system_update_alt),
            selectedIcon: Icon(Icons.system_update_alt, color: Color(0xFF00F2FE)),
            label: 'Self-Update',
          ),
        ],
      ),
    );
  }
}

// ---------------------------------------------------------------------------
// 1. Cockpit & Telemetry Screen
// ---------------------------------------------------------------------------
class CockpitScreen extends StatelessWidget {
  final BleBridgeService ble;
  final AssistNowService assistNow;
  final ProxyService proxy;
  final IdentityService identity;
  final OmmIntercomService omm;
  final VoidCallback? onNavigateToIdentity;

  const CockpitScreen({
    super.key,
    required this.ble,
    required this.assistNow,
    required this.proxy,
    required this.identity,
    required this.omm,
    this.onNavigateToIdentity,
  });

  @override
  Widget build(BuildContext context) {
    return ListenableBuilder(
      listenable: Listenable.merge([ble, assistNow, proxy, identity, omm]),
      builder: (context, _) {
        return SingleChildScrollView(
          padding: const EdgeInsets.all(16),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // 0. Active Crew & Machine Summary Card
              Card(
                color: const Color(0xFF0E1422),
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(14),
                  side: BorderSide(
                    color: const Color(0xFF00F2FE).withValues(alpha: 0.35),
                  ),
                ),
                child: Padding(
                  padding: const EdgeInsets.symmetric(horizontal: 14, vertical: 12),
                  child: Row(
                    children: [
                      const Text('🪪', style: TextStyle(fontSize: 24)),
                      const SizedBox(width: 12),
                      Expanded(
                        child: Column(
                          crossAxisAlignment: CrossAxisAlignment.start,
                          children: [
                            Text(
                              '${identity.bikeName} · ${identity.riderName} (${identity.pacingProfileLabel})',
                              style: const TextStyle(fontWeight: FontWeight.bold, fontSize: 14),
                            ),
                            const SizedBox(height: 2),
                            Text(
                              identity.isPillionPresent
                                  ? 'Duo-Modus: Sozius (${identity.pillionName}) an Bord · Announce Aktiv'
                                  : 'Solo-Fahrt: Nur Fahrer im Schwarm announced',
                              style: TextStyle(
                                fontSize: 11,
                                color: identity.isPillionPresent ? const Color(0xFF00E676) : Colors.white70,
                              ),
                            ),
                          ],
                        ),
                      ),
                      if (onNavigateToIdentity != null)
                        TextButton.icon(
                          style: TextButton.styleFrom(
                            foregroundColor: const Color(0xFF00F2FE),
                            padding: const EdgeInsets.symmetric(horizontal: 8),
                          ),
                          onPressed: onNavigateToIdentity,
                          icon: const Icon(Icons.edit, size: 14),
                          label: const Text('Profil', style: TextStyle(fontSize: 12)),
                        ),
                    ],
                  ),
                ),
              ),
              const SizedBox(height: 12),

              // Connection Card
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Text(
                            'Motorrad-Verbindung (BLE)',
                            style: TextStyle(fontSize: 15, fontWeight: FontWeight.bold),
                          ),
                          if (ble.state == BleState.scanning)
                            const SizedBox(
                              width: 16,
                              height: 16,
                              child: CircularProgressIndicator(strokeWidth: 2),
                            ),
                        ],
                      ),
                      const SizedBox(height: 8),
                      Text(
                        ble.statusText,
                        style: TextStyle(color: Colors.white.withValues(alpha: 0.7), fontSize: 13),
                      ),
                      const SizedBox(height: 12),
                      Row(
                        children: [
                          ElevatedButton.icon(
                            style: ElevatedButton.styleFrom(
                              backgroundColor: const Color(0xFF00F2FE).withValues(alpha: 0.15),
                              foregroundColor: const Color(0xFF00F2FE),
                            ),
                            onPressed: () {
                              if (ble.isConnected) {
                                ble.disconnect();
                              } else {
                                ble.startScan();
                              }
                            },
                            icon: Icon(ble.isConnected ? Icons.link_off : Icons.search),
                            label: Text(ble.isConnected ? 'Trennen' : 'Scan starten'),
                          ),
                        ],
                      ),
                      if (ble.scanResults.isNotEmpty && !ble.isConnected) ...[
                        const Divider(height: 24),
                        const Text('Gefundene Geräte:', style: TextStyle(fontSize: 12, color: Colors.grey)),
                        const SizedBox(height: 6),
                        ...ble.scanResults.map((r) => ListTile(
                              dense: true,
                              contentPadding: EdgeInsets.zero,
                              leading: const Icon(Icons.bluetooth, color: Color(0xFF00F2FE)),
                              title: Text(r.device.platformName.isEmpty ? 'OMB-CENTRAL' : r.device.platformName),
                              subtitle: Text(r.device.remoteId.str, style: const TextStyle(fontSize: 11)),
                              trailing: ElevatedButton(
                                onPressed: () => ble.connectToDevice(r.device),
                                child: const Text('Verbinden'),
                              ),
                            )),
                      ],
                    ],
                  ),
                ),
              ),

              if (ble.hwLostMask != 0) ...[
                Container(
                  padding: const EdgeInsets.all(12),
                  decoration: BoxDecoration(
                    color: Colors.redAccent.withValues(alpha: 0.15),
                    borderRadius: BorderRadius.circular(12),
                    border: Border.all(color: Colors.redAccent),
                  ),
                  child: Row(
                    children: [
                      const Icon(Icons.warning, color: Colors.redAccent, size: 24),
                      const SizedBox(width: 12),
                      Expanded(
                        child: Column(
                          crossAxisAlignment: CrossAxisAlignment.start,
                          children: [
                            const Text(
                              'Hardware-Verlust / Anomalie erkannt!',
                              style: TextStyle(fontWeight: FontWeight.bold, color: Colors.redAccent, fontSize: 13),
                            ),
                            Text(
                              'NVS-Baseline Abweichung (Maske: 0x${ble.hwLostMask.toRadixString(16).toUpperCase()}). Ein Modul antwortet nicht.',
                              style: const TextStyle(fontSize: 11, color: Colors.white70),
                            ),
                          ],
                        ),
                      ),
                      TextButton(
                        onPressed: () => ble.sendControlCommand([0x41, 0x03]),
                        child: const Text('Re-Scan', style: TextStyle(color: Color(0xFF00F2FE), fontSize: 11)),
                      ),
                    ],
                  ),
                ),
                const SizedBox(height: 16),
              ],

              // Live Telemetry Grid (6 Metrics)
              GridView.count(
                crossAxisCount: 2,
                shrinkWrap: true,
                physics: const NeverScrollableScrollPhysics(),
                mainAxisSpacing: 12,
                crossAxisSpacing: 12,
                childAspectRatio: 1.4,
                children: [
                  _metricTile(
                    title: 'Bordnetz (KL30)',
                    value: '${ble.batteryVoltage.toStringAsFixed(1)} V',
                    icon: Icons.battery_charging_full,
                    color: ble.batteryVoltage > 12.2 ? const Color(0xFF00E676) : Colors.orangeAccent,
                    subtext: ble.ignitionOn ? 'KL15: ${ble.ignitionVoltage.toStringAsFixed(1)} V' : 'Standby (Zdg AUS)',
                  ),
                  _metricTile(
                    title: 'Schräglage (IMU)',
                    value: '${ble.leanAngle.abs().toStringAsFixed(1)}°',
                    icon: Icons.screen_rotation,
                    color: const Color(0xFF00F2FE),
                    subtext: ble.leanAngle == 0 ? 'Aufrecht' : (ble.leanAngle < 0 ? 'Linksneigung' : 'Rechtsneigung'),
                  ),
                  _metricTile(
                    title: 'Radar 2.0 (77 GHz)',
                    value: ble.radarAlertLevel == 0
                        ? 'FREI'
                        : (ble.radarAlertLevel == 1 ? 'ANNÄHERUNG' : 'WARNUNG!'),
                    icon: Icons.radar,
                    color: ble.radarAlertLevel == 0
                        ? const Color(0xFF00E676)
                        : (ble.radarAlertLevel == 1 ? Colors.orangeAccent : Colors.redAccent),
                    subtext: 'Heck-Transceiver',
                  ),
                  _metricTile(
                    title: 'GNSS Fix (SAM-M10Q)',
                    value: ble.gnss3dFix ? '3D FIX' : 'SUCHE...',
                    icon: Icons.satellite_alt,
                    color: ble.gnss3dFix ? const Color(0xFF00E676) : Colors.orangeAccent,
                    subtext: 'Front-Node PCBA 05',
                  ),
                  _metricTile(
                    title: 'Keyfob / Remote',
                    value: '${ble.remoteBatPct} %',
                    icon: Icons.vpn_key,
                    color: ble.remoteBatPct > 20 ? const Color(0xFF00E676) : Colors.orangeAccent,
                    subtext: 'Smart-Beacon NVS',
                  ),
                  _metricTile(
                    title: 'Mobilfunk-Proxy',
                    value: proxy.isRunning ? 'AKTIV' : 'STANDBY',
                    icon: Icons.cell_tower,
                    color: proxy.isRunning ? const Color(0xFF00F2FE) : Colors.grey,
                    subtext: 'Port ${proxy.port} (Cellular)',
                  ),
                ],
              ),

              const SizedBox(height: 16),

              // OMM Intercom & Radio Card (Kapitel 4b)
              _buildOmmRadioCard(context),

              const SizedBox(height: 16),

              // A-GPS Instant Fix Injection Card
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        children: [
                          const Icon(Icons.gps_fixed, color: Color(0xFF00F2FE)),
                          const SizedBox(width: 8),
                          const Text(
                            'u-blox AssistNow A-GPS Instant-Fix',
                            style: TextStyle(fontWeight: FontWeight.bold, fontSize: 15),
                          ),
                        ],
                      ),
                      const SizedBox(height: 8),
                      Text(
                        'Lädt u-blox MGA-Ephemeriden (~3-8 kB) über Mobilfunk und speist sie via BLE in den SAM-M10Q GNSS-Chip ein. TTFF sinkt von ~30s auf < 1.5s!',
                        style: TextStyle(color: Colors.white.withValues(alpha: 0.7), fontSize: 12),
                      ),
                      const SizedBox(height: 12),
                      Text(
                        'Status: ${assistNow.status}',
                        style: const TextStyle(fontSize: 12, fontWeight: FontWeight.w600),
                      ),
                      const SizedBox(height: 12),
                      ElevatedButton.icon(
                        style: ElevatedButton.styleFrom(
                          backgroundColor: const Color(0xFF00F2FE).withValues(alpha: 0.15),
                          foregroundColor: const Color(0xFF00F2FE),
                        ),
                        onPressed: assistNow.isFetching
                            ? null
                            : () async {
                                final data = await assistNow.fetchMGAData();
                                if (data != null && ble.isConnected) {
                                  await ble.injectAssistNowData(data);
                                }
                              },
                        icon: assistNow.isFetching
                            ? const SizedBox(width: 14, height: 14, child: CircularProgressIndicator(strokeWidth: 2))
                            : const Icon(Icons.bolt),
                        label: const Text('Jetzt MGA-Daten laden & injizieren'),
                      ),
                    ],
                  ),
                ),
              ),
            ],
          ),
        );
      },
    );
  }

  Widget _metricTile({
    required String title,
    required String value,
    required IconData icon,
    required Color color,
    required String subtext,
  }) {
    return Card(
      child: Padding(
        padding: const EdgeInsets.all(12),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          mainAxisAlignment: MainAxisAlignment.spaceBetween,
          children: [
            Row(
              mainAxisAlignment: MainAxisAlignment.spaceBetween,
              children: [
                Text(title, style: const TextStyle(fontSize: 11, color: Colors.grey)),
                Icon(icon, size: 16, color: color),
              ],
            ),
            Text(value, style: TextStyle(fontSize: 19, fontWeight: FontWeight.bold, color: color)),
            Text(subtext, style: TextStyle(fontSize: 10, color: Colors.white.withValues(alpha: 0.5))),
          ],
        ),
      ),
    );
  }

  Widget _buildOmmRadioCard(BuildContext context) {
    final isDmr = omm.omm446Mode == 'dmr';
    final isTx = omm.isPttActive;

    return Card(
      shape: RoundedRectangleBorder(
        borderRadius: BorderRadius.circular(16),
        side: BorderSide(
          color: isTx
              ? Colors.redAccent
              : const Color(0xFF00F2FE).withValues(alpha: 0.3),
          width: isTx ? 2.0 : 1.0,
        ),
      ),
      child: Padding(
        padding: const EdgeInsets.all(16),
        child: Column(
          crossAxisAlignment: CrossAxisAlignment.start,
          children: [
            // Header
            Row(
              children: [
                Container(
                  padding: const EdgeInsets.all(8),
                  decoration: BoxDecoration(
                    color: (isTx ? Colors.redAccent : const Color(0xFF00F2FE)).withValues(alpha: 0.15),
                    borderRadius: BorderRadius.circular(10),
                  ),
                  child: Icon(
                    Icons.settings_input_antenna,
                    color: isTx ? Colors.redAccent : const Color(0xFF00F2FE),
                    size: 20,
                  ),
                ),
                const SizedBox(width: 10),
                Expanded(
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      const Text(
                        'OMM Funk & Intercom Zentrale',
                        style: TextStyle(fontWeight: FontWeight.bold, fontSize: 15),
                      ),
                      Text(
                        'PMR446 / DMR (PCBA 10) & 2.4G HD-Mesh (PCBA 09)',
                        style: TextStyle(color: Colors.white.withValues(alpha: 0.6), fontSize: 11),
                      ),
                    ],
                  ),
                ),
                Container(
                  padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 4),
                  decoration: BoxDecoration(
                    color: (omm.omm446Power == 'high' ? const Color(0xFF00E676) : Colors.orangeAccent).withValues(alpha: 0.15),
                    borderRadius: BorderRadius.circular(8),
                    border: Border.all(
                      color: omm.omm446Power == 'high' ? const Color(0xFF00E676) : Colors.orangeAccent,
                    ),
                  ),
                  child: Text(
                    omm.omm446Power == 'high' ? '0.5W BIKE' : '0.2W HELM',
                    style: TextStyle(
                      fontSize: 10,
                      fontWeight: FontWeight.bold,
                      color: omm.omm446Power == 'high' ? const Color(0xFF00E676) : Colors.orangeAccent,
                    ),
                  ),
                ),
              ],
            ),

            const SizedBox(height: 14),

            // Mode Selector: Analog PMR vs DMR Tier I
            Row(
              children: [
                Expanded(
                  child: ChoiceChip(
                    label: const Center(child: Text('ANALOG PMR446', style: TextStyle(fontSize: 11, fontWeight: FontWeight.bold))),
                    selected: !isDmr,
                    selectedColor: const Color(0xFF00F2FE).withValues(alpha: 0.25),
                    backgroundColor: Colors.white.withValues(alpha: 0.05),
                    side: BorderSide(
                      color: !isDmr ? const Color(0xFF00F2FE) : Colors.transparent,
                    ),
                    onSelected: (val) {
                      if (val) omm.setOmm446Mode('analog', ble: ble);
                    },
                  ),
                ),
                const SizedBox(width: 8),
                Expanded(
                  child: ChoiceChip(
                    label: const Center(child: Text('DMR TIER I DIGITAL', style: TextStyle(fontSize: 11, fontWeight: FontWeight.bold))),
                    selected: isDmr,
                    selectedColor: const Color(0xFF00F2FE).withValues(alpha: 0.25),
                    backgroundColor: Colors.white.withValues(alpha: 0.05),
                    side: BorderSide(
                      color: isDmr ? const Color(0xFF00F2FE) : Colors.transparent,
                    ),
                    onSelected: (val) {
                      if (val) omm.setOmm446Mode('dmr', ble: ble);
                    },
                  ),
                ),
              ],
            ),

            const SizedBox(height: 14),

            // Digital Frequency & Channel Display (OLED Style)
            Container(
              width: double.infinity,
              padding: const EdgeInsets.symmetric(horizontal: 16, vertical: 12),
              decoration: BoxDecoration(
                color: const Color(0xFF090D14),
                borderRadius: BorderRadius.circular(12),
                border: Border.all(
                  color: isTx
                      ? Colors.redAccent.withValues(alpha: 0.7)
                      : const Color(0xFF00F2FE).withValues(alpha: 0.3),
                ),
              ),
              child: Column(
                children: [
                  Row(
                    mainAxisAlignment: MainAxisAlignment.spaceBetween,
                    children: [
                      IconButton(
                        icon: const Icon(Icons.arrow_back_ios, size: 18),
                        color: const Color(0xFF00F2FE),
                        onPressed: omm.omm446Channel > 1
                            ? () => omm.setOmm446Channel(omm.omm446Channel - 1, ble: ble)
                            : null,
                      ),
                      Column(
                        children: [
                          Text(
                            'CH ${omm.omm446Channel.toString().padLeft(2, '0')}',
                            style: TextStyle(
                              fontFamily: 'monospace',
                              fontSize: 26,
                              fontWeight: FontWeight.bold,
                              letterSpacing: 2,
                              color: isTx ? Colors.redAccent : const Color(0xFF00F2FE),
                            ),
                          ),
                          Text(
                            '${omm.currentFrequency.toStringAsFixed(5)} MHz',
                            style: const TextStyle(
                              fontFamily: 'monospace',
                              fontSize: 14,
                              color: Colors.white70,
                            ),
                          ),
                        ],
                      ),
                      IconButton(
                        icon: const Icon(Icons.arrow_forward_ios, size: 18),
                        color: const Color(0xFF00F2FE),
                        onPressed: omm.omm446Channel < 16
                            ? () => omm.setOmm446Channel(omm.omm446Channel + 1, ble: ble)
                            : null,
                      ),
                    ],
                  ),
                  const SizedBox(height: 4),
                  Text(
                    omm.channelDescription,
                    style: TextStyle(
                      fontSize: 11,
                      color: omm.omm446Channel == 8 ? const Color(0xFF00E676) : Colors.white54,
                      fontWeight: omm.omm446Channel == 8 ? FontWeight.bold : FontWeight.normal,
                    ),
                  ),
                ],
              ),
            ),

            const SizedBox(height: 14),

            // CTCSS / Color Code & Squelch Controls
            Row(
              children: [
                Expanded(
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Text(
                        !isDmr ? 'CTCSS Subton (0..38)' : 'DMR Color Code (1..16)',
                        style: const TextStyle(fontSize: 11, color: Colors.grey),
                      ),
                      const SizedBox(height: 4),
                      if (!isDmr)
                        DropdownButtonFormField<int>(
                          initialValue: omm.omm446Ctcss,
                          isExpanded: true,
                          decoration: InputDecoration(
                            isDense: true,
                            contentPadding: const EdgeInsets.symmetric(horizontal: 10, vertical: 8),
                            filled: true,
                            fillColor: const Color(0xFF0E1422),
                            border: OutlineInputBorder(borderRadius: BorderRadius.circular(8)),
                          ),
                          items: List.generate(OmmIntercomService.ctcssTones.length, (idx) {
                            final tone = OmmIntercomService.ctcssTones[idx];
                            final label = idx == 0 ? '00: Off (Carrier)' : '$idx (${tone.toStringAsFixed(1)} Hz)';
                            return DropdownMenuItem<int>(
                              value: idx,
                              child: Text(label, style: const TextStyle(fontSize: 12)),
                            );
                          }),
                          onChanged: (val) {
                            if (val != null) omm.setOmm446Ctcss(val, ble: ble);
                          },
                        )
                      else
                        DropdownButtonFormField<int>(
                          initialValue: omm.omm446ColorCode,
                          isExpanded: true,
                          decoration: InputDecoration(
                            isDense: true,
                            contentPadding: const EdgeInsets.symmetric(horizontal: 10, vertical: 8),
                            filled: true,
                            fillColor: const Color(0xFF0E1422),
                            border: OutlineInputBorder(borderRadius: BorderRadius.circular(8)),
                          ),
                          items: List.generate(16, (idx) => idx + 1).map((cc) {
                            return DropdownMenuItem<int>(
                              value: cc,
                              child: Text('CC $cc', style: const TextStyle(fontSize: 12)),
                            );
                          }).toList(),
                          onChanged: (val) {
                            if (val != null) omm.setOmm446ColorCode(val, ble: ble);
                          },
                        ),
                    ],
                  ),
                ),
                const SizedBox(width: 12),
                Expanded(
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Text('Rauschsperre (SQL)', style: TextStyle(fontSize: 11, color: Colors.grey)),
                          Text('Stufe ${omm.omm446Squelch}', style: const TextStyle(fontSize: 11, fontWeight: FontWeight.bold, color: Color(0xFF00F2FE))),
                        ],
                      ),
                      Slider(
                        value: omm.omm446Squelch.toDouble(),
                        min: 1,
                        max: 8,
                        divisions: 7,
                        activeColor: const Color(0xFF00F2FE),
                        onChanged: (val) => omm.setOmm446Squelch(val.round(), ble: ble),
                      ),
                    ],
                  ),
                ),
              ],
            ),

            const SizedBox(height: 8),

            // Sendeleistung Switcher (0.5W Bike vs 0.2W Helm)
            Row(
              children: [
                const Text('Dual-Power:', style: TextStyle(fontSize: 11, color: Colors.grey)),
                const SizedBox(width: 8),
                ChoiceChip(
                  label: const Text('0.5W Bike (12V)', style: TextStyle(fontSize: 11)),
                  selected: omm.omm446Power == 'high',
                  selectedColor: const Color(0xFF00E676).withValues(alpha: 0.25),
                  onSelected: (val) {
                    if (val) omm.setOmm446Power('high', ble: ble);
                  },
                ),
                const SizedBox(width: 6),
                ChoiceChip(
                  label: const Text('0.2W Helm (Akku)', style: TextStyle(fontSize: 11)),
                  selected: omm.omm446Power == 'low',
                  selectedColor: Colors.orangeAccent.withValues(alpha: 0.25),
                  onSelected: (val) {
                    if (val) omm.setOmm446Power('low', ble: ble);
                  },
                ),
              ],
            ),

            const SizedBox(height: 14),

            // Tactile PTT Button (Hold to Talk)
            GestureDetector(
              onTapDown: (_) => omm.setPtt(true, ble: ble),
              onTapUp: (_) => omm.setPtt(false, ble: ble),
              onTapCancel: () => omm.setPtt(false, ble: ble),
              child: AnimatedContainer(
                duration: const Duration(milliseconds: 150),
                width: double.infinity,
                padding: const EdgeInsets.symmetric(vertical: 16),
                decoration: BoxDecoration(
                  gradient: LinearGradient(
                    colors: isTx
                        ? [const Color(0xFFFF1744), const Color(0xFFD50000)]
                        : [const Color(0xFF132238), const Color(0xFF0E1A2C)],
                  ),
                  borderRadius: BorderRadius.circular(14),
                  border: Border.all(
                    color: isTx ? Colors.redAccent : const Color(0xFF00F2FE).withValues(alpha: 0.4),
                    width: 2,
                  ),
                  boxShadow: isTx
                      ? [
                          BoxShadow(
                            color: Colors.redAccent.withValues(alpha: 0.6),
                            blurRadius: 16,
                            spreadRadius: 2,
                          )
                        ]
                      : [],
                ),
                child: Row(
                  mainAxisAlignment: MainAxisAlignment.center,
                  children: [
                    Icon(
                      isTx ? Icons.mic : Icons.mic_none,
                      color: isTx ? Colors.white : const Color(0xFF00F2FE),
                      size: 26,
                    ),
                    const SizedBox(width: 10),
                    Text(
                      isTx ? 'SENDE AKTIV (TX) · PTT GEDRÜCKT' : 'HALTEN ZUM SPRECHEN (PTT)',
                      style: TextStyle(
                        fontWeight: FontWeight.bold,
                        fontSize: 13,
                        letterSpacing: 1.1,
                        color: isTx ? Colors.white : const Color(0xFF00F2FE),
                      ),
                    ),
                  ],
                ),
              ),
            ),

            const Divider(height: 28),

            // OMM 2.4 GHz HD-Mesh Sub-Panel (PCBA 09)
            Row(
              children: [
                const Icon(Icons.hub, color: Color(0xFF00E676), size: 18),
                const SizedBox(width: 8),
                const Text(
                  'OMM 2.4 GHz HD-Mesh (PCBA 09)',
                  style: TextStyle(fontWeight: FontWeight.bold, fontSize: 13),
                ),
                const Spacer(),
                Container(
                  padding: const EdgeInsets.symmetric(horizontal: 6, vertical: 2),
                  decoration: BoxDecoration(
                    color: const Color(0xFF00E676).withValues(alpha: 0.15),
                    borderRadius: BorderRadius.circular(6),
                  ),
                  child: Text(
                    '${omm.omm24PeersCount} Helme im Nahfeld',
                    style: const TextStyle(fontSize: 10, color: Color(0xFF00E676), fontWeight: FontWeight.bold),
                  ),
                ),
              ],
            ),
            const SizedBox(height: 10),
            Row(
              children: [
                Expanded(
                  child: DropdownButtonFormField<String>(
                    initialValue: omm.omm24MeshMode,
                    decoration: InputDecoration(
                      labelText: 'Mesh-Modus',
                      isDense: true,
                      contentPadding: const EdgeInsets.symmetric(horizontal: 10, vertical: 8),
                      filled: true,
                      fillColor: const Color(0xFF0E1422),
                      border: OutlineInputBorder(borderRadius: BorderRadius.circular(8)),
                    ),
                    items: const [
                      DropdownMenuItem(value: 'open', child: Text('Open Convoy', style: TextStyle(fontSize: 12))),
                      DropdownMenuItem(value: 'private', child: Text('Private AES-128', style: TextStyle(fontSize: 12))),
                    ],
                    onChanged: (val) {
                      if (val != null) omm.setOmm24MeshMode(val, ble: ble);
                    },
                  ),
                ),
                const SizedBox(width: 10),
                Expanded(
                  child: DropdownButtonFormField<int>(
                    initialValue: omm.omm24Channel,
                    decoration: InputDecoration(
                      labelText: 'Mesh-Kanal',
                      isDense: true,
                      contentPadding: const EdgeInsets.symmetric(horizontal: 10, vertical: 8),
                      filled: true,
                      fillColor: const Color(0xFF0E1422),
                      border: OutlineInputBorder(borderRadius: BorderRadius.circular(8)),
                    ),
                    items: List.generate(16, (i) => i + 1).map((ch) {
                      return DropdownMenuItem<int>(
                        value: ch,
                        child: Text('Kanal $ch (2.4 GHz)', style: const TextStyle(fontSize: 12)),
                      );
                    }).toList(),
                    onChanged: (val) {
                      if (val != null) omm.setOmm24Channel(val, ble: ble);
                    },
                  ),
                ),
              ],
            ),
            const SizedBox(height: 8),
            Row(
              children: [
                const Text('Intercom Lautstärke:', style: TextStyle(fontSize: 11, color: Colors.grey)),
                const SizedBox(width: 8),
                Expanded(
                  child: Slider(
                    value: omm.omm24Volume.toDouble(),
                    min: 0,
                    max: 100,
                    divisions: 20,
                    activeColor: const Color(0xFF00E676),
                    onChanged: (val) => omm.setOmm24Volume(val.round(), ble: ble),
                  ),
                ),
                Text('${omm.omm24Volume}%', style: const TextStyle(fontSize: 11, fontWeight: FontWeight.bold, color: Color(0xFF00E676))),
              ],
            ),
          ],
        ),
      ),
    );
  }
}

// ---------------------------------------------------------------------------
// 1b. Fahrzeug- & Besatzungs-Identität (SSOT & Schwarm-Profil)
// ---------------------------------------------------------------------------
class IdentityScreen extends StatefulWidget {
  final IdentityService identity;
  final BleBridgeService ble;

  const IdentityScreen({
    super.key,
    required this.identity,
    required this.ble,
  });

  @override
  State<IdentityScreen> createState() => _IdentityScreenState();
}

class _IdentityScreenState extends State<IdentityScreen> {
  late TextEditingController _bikeNameCtrl;
  late TextEditingController _riderNameCtrl;
  late TextEditingController _pillionNameCtrl;
  String _pacingProfile = 'fast_duo';
  int _doubtTimerSec = 15;

  @override
  void initState() {
    super.initState();
    _bikeNameCtrl = TextEditingController(text: widget.identity.bikeName);
    _riderNameCtrl = TextEditingController(text: widget.identity.riderName);
    _pillionNameCtrl = TextEditingController(text: widget.identity.pillionName);
    _pacingProfile = widget.identity.pacingProfile;
    _doubtTimerSec = widget.identity.doubtTimerSec;
  }

  @override
  void dispose() {
    _bikeNameCtrl.dispose();
    _riderNameCtrl.dispose();
    _pillionNameCtrl.dispose();
    super.dispose();
  }

  void _saveAll() {
    widget.identity.save(
      bikeName: _bikeNameCtrl.text,
      pacingProfile: _pacingProfile,
      doubtTimerSec: _doubtTimerSec,
      riderName: _riderNameCtrl.text,
      pillionName: _pillionNameCtrl.text,
      ble: widget.ble,
    );
    ScaffoldMessenger.of(context).showSnackBar(
      SnackBar(
        backgroundColor: const Color(0xFF131B2E),
        content: Row(
          children: [
            const Icon(Icons.check_circle, color: Color(0xFF00E676)),
            const SizedBox(width: 8),
            Expanded(
              child: Text(
                widget.ble.isConnected
                    ? 'Identität auf Zentralbox gesichert & synchron!'
                    : 'Identität lokal gesichert (Wird bei BLE-Connect synchronisiert)',
                style: const TextStyle(color: Colors.white, fontSize: 13),
              ),
            ),
          ],
        ),
      ),
    );
  }

  @override
  Widget build(BuildContext context) {
    return ListenableBuilder(
      listenable: Listenable.merge([widget.identity, widget.ble]),
      builder: (context, _) {
        final isDuo = widget.identity.isPillionPresent;
        final bleOnline = widget.ble.isConnected;

        return SingleChildScrollView(
          padding: const EdgeInsets.all(16),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Header Card with Node ID & Status
              Card(
                child: Container(
                  decoration: BoxDecoration(
                    borderRadius: BorderRadius.circular(16),
                    border: const Border(
                      left: BorderSide(color: Color(0xFF00F2FE), width: 4),
                    ),
                  ),
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Row(
                            children: [
                              Text('🪪', style: TextStyle(fontSize: 22)),
                              SizedBox(width: 8),
                              Text(
                                'Fahrzeug & Besatzung',
                                style: TextStyle(fontSize: 16, fontWeight: FontWeight.bold),
                              ),
                            ],
                          ),
                          Container(
                            padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 4),
                            decoration: BoxDecoration(
                              color: const Color(0xFF00F2FE).withValues(alpha: 0.15),
                              borderRadius: BorderRadius.circular(8),
                              border: Border.all(color: const Color(0xFF00F2FE).withValues(alpha: 0.3)),
                            ),
                            child: Text(
                              'Node: ${widget.identity.nodeIdHex}',
                              style: const TextStyle(
                                fontSize: 11,
                                fontWeight: FontWeight.bold,
                                color: Color(0xFF00F2FE),
                              ),
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 6),
                      Text(
                        'Hardware-gebundene Identitäten der Zentralbox (SSOT) für LoRa-Discovery, Relativ-Radar & TTS-Ansagen.',
                        style: TextStyle(color: Colors.white.withValues(alpha: 0.7), fontSize: 12),
                      ),
                      const SizedBox(height: 10),
                      Row(
                        children: [
                          Icon(
                            bleOnline ? Icons.cloud_done : Icons.storage,
                            size: 14,
                            color: bleOnline ? const Color(0xFF00E676) : Colors.orangeAccent,
                          ),
                          const SizedBox(width: 6),
                          Text(
                            bleOnline ? 'Zentralbox NVS synchron (Live BLE)' : 'Lokaler Cache aktiv (Zentralbox Standby)',
                            style: TextStyle(
                              fontSize: 11,
                              fontWeight: FontWeight.w600,
                              color: bleOnline ? const Color(0xFF00E676) : Colors.orangeAccent,
                            ),
                          ),
                        ],
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 1. Fahrzeug-Identität (Bike Entity)
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Row(
                            children: [
                              Icon(Icons.two_wheeler, color: Color(0xFFFF6B00)),
                              SizedBox(width: 8),
                              Text(
                                'Motorrad / Fahrzeug-Identität',
                                style: TextStyle(fontWeight: FontWeight.bold, fontSize: 14),
                              ),
                            ],
                          ),
                          Text(
                            'UID: ${widget.identity.bikeUid}',
                            style: TextStyle(fontFamily: 'monospace', fontSize: 10, color: Colors.white.withValues(alpha: 0.5)),
                          ),
                        ],
                      ),
                      const SizedBox(height: 14),
                      TextField(
                        controller: _bikeNameCtrl,
                        decoration: InputDecoration(
                          labelText: 'Fahrzeug-Name / Bike-Alias',
                          hintText: 'z. B. Harley Road Glide ST CVO oder BMW R1250GS',
                          labelStyle: TextStyle(color: Colors.white.withValues(alpha: 0.7), fontSize: 13),
                          filled: true,
                          fillColor: Colors.black.withValues(alpha: 0.25),
                          border: OutlineInputBorder(borderRadius: BorderRadius.circular(10)),
                          prefixIcon: const Icon(Icons.edit, size: 18),
                        ),
                        onChanged: (val) => widget.identity.save(bikeName: val, ble: widget.ble),
                      ),
                      const SizedBox(height: 12),
                      DropdownButtonFormField<String>(
                        initialValue: _pacingProfile,
                        decoration: InputDecoration(
                          labelText: 'Fahrstil & Gruppen-Dynamik (Doubt-Timer)',
                          labelStyle: TextStyle(color: Colors.white.withValues(alpha: 0.7), fontSize: 13),
                          filled: true,
                          fillColor: Colors.black.withValues(alpha: 0.25),
                          border: OutlineInputBorder(borderRadius: BorderRadius.circular(10)),
                          prefixIcon: const Icon(Icons.timer_outlined, size: 18),
                        ),
                        dropdownColor: const Color(0xFF131B2E),
                        items: const [
                          DropdownMenuItem(value: 'fast_duo', child: Text('🏁 Duo / Flotte Truppe (Doubt-Timer: 15s)')),
                          DropdownMenuItem(value: 'dynamic_tour', child: Text('🏍️ Dynamische Tour (Doubt-Timer: 25s)')),
                          DropdownMenuItem(value: 'group_standard', child: Text('👥 Standard / Gemischte Gruppe (Doubt-Timer: 35s)')),
                          DropdownMenuItem(value: 'cruising_large_group', child: Text('☕ Gemütlich / Große Kolonne (Doubt-Timer: 50s)')),
                          DropdownMenuItem(value: 'custom', child: Text('⚙️ Benutzerdefiniert (10–90s)')),
                        ],
                        onChanged: (val) {
                          if (val != null) {
                            setState(() => _pacingProfile = val);
                            widget.identity.save(pacingProfile: val, ble: widget.ble);
                          }
                        },
                      ),
                      if (_pacingProfile == 'custom') ...[
                        const SizedBox(height: 10),
                        Container(
                          padding: const EdgeInsets.symmetric(horizontal: 12, vertical: 8),
                          decoration: BoxDecoration(
                            color: Colors.black.withValues(alpha: 0.25),
                            borderRadius: BorderRadius.circular(10),
                            border: Border.all(color: const Color(0xFF00F2FE).withValues(alpha: 0.2)),
                          ),
                          child: Row(
                            children: [
                              const Text('Doubt-Timer:', style: TextStyle(fontSize: 12, color: Colors.white70)),
                              const SizedBox(width: 8),
                              Text(
                                '${_doubtTimerSec}s',
                                style: const TextStyle(fontSize: 14, fontWeight: FontWeight.bold, color: Color(0xFF00F2FE)),
                              ),
                              Expanded(
                                child: Slider(
                                  value: _doubtTimerSec.toDouble().clamp(10.0, 90.0),
                                  min: 10,
                                  max: 90,
                                  divisions: 16,
                                  activeColor: const Color(0xFF00F2FE),
                                  onChanged: (val) {
                                    final sec = val.round();
                                    setState(() => _doubtTimerSec = sec);
                                    widget.identity.save(doubtTimerSec: sec, ble: widget.ble);
                                  },
                                ),
                              ),
                            ],
                          ),
                        ),
                      ],
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 2. Besatzung: Fahrer & Sozius Slots
              Row(
                children: [
                  // Fahrer Slot Card
                  Expanded(
                    child: Card(
                      color: const Color(0xFF0A84FF).withValues(alpha: 0.08),
                      child: Padding(
                        padding: const EdgeInsets.all(14),
                        child: Column(
                          crossAxisAlignment: CrossAxisAlignment.start,
                          children: [
                            Row(
                              mainAxisAlignment: MainAxisAlignment.spaceBetween,
                              children: [
                                const Row(
                                  children: [
                                    Icon(Icons.person, color: Color(0xFF00F2FE), size: 18),
                                    SizedBox(width: 6),
                                    Text('Fahrer', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 13)),
                                  ],
                                ),
                                Container(
                                  padding: const EdgeInsets.symmetric(horizontal: 6, vertical: 2),
                                  decoration: BoxDecoration(
                                    color: const Color(0xFF00E676).withValues(alpha: 0.15),
                                    borderRadius: BorderRadius.circular(6),
                                  ),
                                  child: const Text('🟢 Aktiv', style: TextStyle(color: Color(0xFF00E676), fontSize: 10, fontWeight: FontWeight.bold)),
                                ),
                              ],
                            ),
                            const SizedBox(height: 10),
                            TextField(
                              controller: _riderNameCtrl,
                              decoration: InputDecoration(
                                labelText: 'Fahrer-Rufzeichen',
                                hintText: 'z. B. Michael',
                                labelStyle: TextStyle(color: Colors.white.withValues(alpha: 0.7), fontSize: 12),
                                filled: true,
                                fillColor: Colors.black.withValues(alpha: 0.3),
                                border: OutlineInputBorder(borderRadius: BorderRadius.circular(8)),
                                isDense: true,
                              ),
                              onChanged: (val) => widget.identity.save(riderName: val, ble: widget.ble),
                            ),
                            const SizedBox(height: 6),
                            Text(
                              'Rolle: ROLE_RIDER (0x01)',
                              style: TextStyle(fontSize: 10, color: Colors.white.withValues(alpha: 0.5)),
                            ),
                          ],
                        ),
                      ),
                    ),
                  ),

                  const SizedBox(width: 12),

                  // Sozius Slot Card
                  Expanded(
                    child: Card(
                      color: isDuo
                          ? const Color(0xFFFF9F0A).withValues(alpha: 0.08)
                          : Colors.white.withValues(alpha: 0.02),
                      child: Padding(
                        padding: const EdgeInsets.all(14),
                        child: Column(
                          crossAxisAlignment: CrossAxisAlignment.start,
                          children: [
                            Row(
                              mainAxisAlignment: MainAxisAlignment.spaceBetween,
                              children: [
                                const Row(
                                  children: [
                                    Icon(Icons.group, color: Color(0xFFFF9F0A), size: 18),
                                    SizedBox(width: 6),
                                    Text('Sozius', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 13)),
                                  ],
                                ),
                                Container(
                                  padding: const EdgeInsets.symmetric(horizontal: 6, vertical: 2),
                                  decoration: BoxDecoration(
                                    color: isDuo
                                        ? const Color(0xFF00E676).withValues(alpha: 0.15)
                                        : Colors.white.withValues(alpha: 0.06),
                                    borderRadius: BorderRadius.circular(6),
                                  ),
                                  child: Text(
                                    isDuo ? '🟢 An Bord' : '⚪ Solo',
                                    style: TextStyle(
                                      color: isDuo ? const Color(0xFF00E676) : Colors.grey,
                                      fontSize: 10,
                                      fontWeight: FontWeight.bold,
                                    ),
                                  ),
                                ),
                              ],
                            ),
                            const SizedBox(height: 10),
                            TextField(
                              controller: _pillionNameCtrl,
                              decoration: InputDecoration(
                                labelText: 'Sozius-Rufzeichen',
                                hintText: 'z. B. Sarah',
                                labelStyle: TextStyle(color: Colors.white.withValues(alpha: 0.7), fontSize: 12),
                                filled: true,
                                fillColor: Colors.black.withValues(alpha: 0.3),
                                border: OutlineInputBorder(borderRadius: BorderRadius.circular(8)),
                                isDense: true,
                              ),
                              onChanged: (val) => widget.identity.save(pillionName: val, ble: widget.ble),
                            ),
                            const SizedBox(height: 6),
                            Text(
                              isDuo ? 'Rolle: ROLE_PILLION (0x02)' : 'Nicht im Schwarm announced',
                              style: TextStyle(fontSize: 10, color: Colors.white.withValues(alpha: 0.5)),
                            ),
                          ],
                        ),
                      ),
                    ),
                  ),
                ],
              ),

              const SizedBox(height: 12),

              // Sozius An Bord Toggle
              Card(
                child: SwitchListTile(
                  title: const Text('Sozius fährt heute mit (An Bord)', style: TextStyle(fontSize: 14, fontWeight: FontWeight.w600)),
                  subtitle: Text(
                    isDuo
                        ? 'Duo-Modus aktiv: Sozius wird im LoRa-Schwarm announced & Audio-Share aktiv.'
                        : 'Solo-Modus: Gespeichertes Sozius-Profil wird strikt NICHT announced.',
                    style: TextStyle(fontSize: 11, color: Colors.white.withValues(alpha: 0.6)),
                  ),
                  value: isDuo,
                  activeThumbColor: const Color(0xFFFF9F0A),
                  onChanged: (val) => widget.identity.save(isPillionPresent: val, ble: widget.ble),
                ),
              ),

              const SizedBox(height: 16),

              // 3. LoRa-Schwarm Announce Vorschau (Was das Bike tatsächlich ins Netz funkt)
              Card(
                color: const Color(0xFF0E1422),
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(14),
                  side: BorderSide(color: const Color(0xFF00E676).withValues(alpha: 0.4), style: BorderStyle.solid),
                ),
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Text(
                            '📡 Aktives LoRa Kanal 1 Schwarm-Discovery-Beacon:',
                            style: TextStyle(fontSize: 11, fontWeight: FontWeight.bold, color: Colors.grey, letterSpacing: 0.5),
                          ),
                          Container(
                            padding: const EdgeInsets.symmetric(horizontal: 6, vertical: 2),
                            decoration: BoxDecoration(
                              color: const Color(0xFF00E676).withValues(alpha: 0.15),
                              borderRadius: BorderRadius.circular(6),
                            ),
                            child: const Text('ETSI 18ms', style: TextStyle(color: Color(0xFF00E676), fontSize: 10, fontWeight: FontWeight.bold)),
                          ),
                        ],
                      ),
                      const SizedBox(height: 8),
                      Text(
                        widget.identity.swarmPreviewText,
                        style: const TextStyle(
                          fontSize: 13,
                          fontWeight: FontWeight.bold,
                          color: Color(0xFF00E676),
                          fontFamily: 'monospace',
                        ),
                      ),
                      const SizedBox(height: 14),
                      SizedBox(
                        width: double.infinity,
                        child: ElevatedButton.icon(
                          style: ElevatedButton.styleFrom(
                            backgroundColor: const Color(0xFF00F2FE).withValues(alpha: 0.15),
                            foregroundColor: const Color(0xFF00F2FE),
                            padding: const EdgeInsets.symmetric(vertical: 12),
                            shape: RoundedRectangleBorder(borderRadius: BorderRadius.circular(10)),
                          ),
                          onPressed: _saveAll,
                          icon: const Icon(Icons.save, size: 18),
                          label: const Text('Auf Zentralbox sichern & synchronisieren'),
                        ),
                      ),
                    ],
                  ),
                ),
              ),
            ],
          ),
        );
      },
    );
  }
}

// ---------------------------------------------------------------------------
// 2. Uplink, 5 GHz Auto-Hotspot, L5 Proxy & V2X / Waze Screen
// ---------------------------------------------------------------------------
class ProxyScreen extends StatefulWidget {
  final ProxyService proxy;
  final HotspotService hotspot;
  final V2xSwarmService v2x;
  final BleBridgeService ble;

  const ProxyScreen({
    super.key,
    required this.proxy,
    required this.hotspot,
    required this.v2x,
    required this.ble,
  });

  @override
  State<ProxyScreen> createState() => _ProxyScreenState();
}

class _ProxyScreenState extends State<ProxyScreen> {
  late final TextEditingController _ssidCtrl;
  late final TextEditingController _passCtrl;

  @override
  void initState() {
    super.initState();
    _ssidCtrl = TextEditingController(text: widget.hotspot.configuredSsid);
    _passCtrl = TextEditingController(text: widget.hotspot.configuredPass);
  }

  @override
  void dispose() {
    _ssidCtrl.dispose();
    _passCtrl.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    final proxy = widget.proxy;
    final hotspot = widget.hotspot;
    final v2x = widget.v2x;
    final ble = widget.ble;

    return ListenableBuilder(
      listenable: Listenable.merge([proxy, hotspot, v2x, ble]),
      builder: (context, _) {
        final isRunning = proxy.isRunning;
        final hp = hotspot.status;
        return SingleChildScrollView(
          padding: const EdgeInsets.all(16),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // 0. 5 GHz Phone Hotspot & PCBA 05 NAPT Uplink Card (COMM_69)
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          Row(
                            children: [
                              Icon(
                                Icons.wifi_tethering,
                                color: hp.active ? const Color(0xFF00E676) : const Color(0xFF00F2FE),
                                size: 28,
                              ),
                              const SizedBox(width: 12),
                              Column(
                                crossAxisAlignment: CrossAxisAlignment.start,
                                children: [
                                  const Text(
                                    '5 GHz Uplink-Hotspot (PCBA 05)',
                                    style: TextStyle(fontWeight: FontWeight.bold, fontSize: 16),
                                  ),
                                  Text(
                                    hp.active
                                        ? 'AKTIV (${hp.mode == "system_tether" ? "5 GHz System-AP" : "Local-Only 5G"}) · ${hp.ssid}'
                                        : 'Inaktiv · wartet auf BLE-Connect',
                                    style: TextStyle(
                                      fontSize: 11,
                                      color: hp.active ? const Color(0xFF00E676) : Colors.grey,
                                    ),
                                  ),
                                ],
                              ),
                            ],
                          ),
                          Switch(
                            value: hotspot.autoStartOnBle,
                            activeThumbColor: const Color(0xFF00F2FE),
                            onChanged: (val) => hotspot.saveConfig(autoStartOnBle: val),
                          ),
                        ],
                      ),
                      const SizedBox(height: 10),
                      Text(
                        'Spannt bei OMB BLE-Verbindung den 5 GHz Uplink-AP auf und meldet SSID/Passwort via BLE (Opcode 0x45) an PCBA 05 (U9 ESP32-C5 -> lwIP NAPT -> 2.4 GHz Cockpit-Navi-AP).',
                        style: TextStyle(fontSize: 11, color: Colors.white.withValues(alpha: 0.78)),
                      ),
                      const SizedBox(height: 12),
                      SwitchListTile(
                        dense: true,
                        contentPadding: EdgeInsets.zero,
                        title: const Text('5 GHz System-Hotspot bevorzugen (volles Navi-NAT)', style: TextStyle(fontSize: 13)),
                        subtitle: const Text(
                          'Aus = automatischer Zero-Touch Local-Only-Hotspot + L5 Mobilfunk-Proxy (ohne Root)',
                          style: TextStyle(fontSize: 11),
                        ),
                        value: hotspot.preferSystemHotspot,
                        onChanged: (val) => hotspot.saveConfig(preferSystemHotspot: val),
                      ),
                      const SizedBox(height: 8),
                      Row(
                        children: [
                          Expanded(
                            child: TextField(
                              controller: _ssidCtrl,
                              decoration: const InputDecoration(
                                labelText: 'Hotspot SSID (5 GHz)',
                                isDense: true,
                                border: OutlineInputBorder(),
                              ),
                            ),
                          ),
                          const SizedBox(width: 8),
                          Expanded(
                            child: TextField(
                              controller: _passCtrl,
                              obscureText: true,
                              decoration: const InputDecoration(
                                labelText: 'WPA2 Passwort',
                                isDense: true,
                                border: OutlineInputBorder(),
                              ),
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 10),
                      Text(
                        hotspot.lastAnnouncedSummary,
                        style: const TextStyle(fontSize: 11, color: Color(0xFF00F2FE)),
                      ),
                      if (hp.error.isNotEmpty) ...[
                        const SizedBox(height: 4),
                        Text(hp.error, style: const TextStyle(fontSize: 11, color: Colors.orangeAccent)),
                      ],
                      const SizedBox(height: 10),
                      Wrap(
                        spacing: 8,
                        runSpacing: 8,
                        children: [
                          ElevatedButton.icon(
                            onPressed: () async {
                              await hotspot.saveConfig(ssid: _ssidCtrl.text, passphrase: _passCtrl.text);
                              await hotspot.startAutoHotspot();
                            },
                            icon: const Icon(Icons.play_arrow, size: 18),
                            label: const Text('Starten & an OMB senden'),
                          ),
                          OutlinedButton.icon(
                            onPressed: () => hotspot.openTetheringSettings(),
                            icon: const Icon(Icons.settings, size: 16),
                            label: const Text('Hotspot-Einstellungen'),
                          ),
                        ],
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 1. Main Control Card (L5 Cellular Proxy)
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          Row(
                            children: [
                              Icon(
                                Icons.cell_tower,
                                color: isRunning ? const Color(0xFF00F2FE) : Colors.grey,
                                size: 28,
                              ),
                              const SizedBox(width: 12),
                              Column(
                                crossAxisAlignment: CrossAxisAlignment.start,
                                children: [
                                  const Text(
                                    'Mobilfunk-Proxy (SOCKS5/HTTP)',
                                    style: TextStyle(fontWeight: FontWeight.bold, fontSize: 16),
                                  ),
                                  Text(
                                    isRunning ? 'Aktiv auf 0.0.0.0:${proxy.port}' : 'Gestoppt',
                                    style: TextStyle(
                                      fontSize: 12,
                                      color: isRunning ? const Color(0xFF00E676) : Colors.grey,
                                    ),
                                  ),
                                ],
                              ),
                            ],
                          ),
                          Switch(
                            value: isRunning,
                            activeThumbColor: const Color(0xFF00F2FE),
                            onChanged: (val) {
                              if (val) {
                                proxy.startProxy();
                              } else {
                                proxy.stopProxy();
                              }
                            },
                          ),
                        ],
                      ),
                      const SizedBox(height: 16),
                      Container(
                        padding: const EdgeInsets.all(12),
                        decoration: BoxDecoration(
                          color: const Color(0xFF00E676).withValues(alpha: 0.1),
                          borderRadius: BorderRadius.circular(10),
                          border: Border.all(color: const Color(0xFF00E676).withValues(alpha: 0.3)),
                        ),
                        child: Row(
                          children: [
                            const Icon(Icons.verified_user, color: Color(0xFF00E676), size: 20),
                            const SizedBox(width: 10),
                            Expanded(
                              child: Text(
                                'Kein VpnService-Slot belegt: Parallel laufende VPNs (Tailscale / Homesphere / WireGuard) bleiben 100% aktiv!',
                                style: TextStyle(color: Colors.white.withValues(alpha: 0.9), fontSize: 11),
                              ),
                            ),
                          ],
                        ),
                      ),
                      const SizedBox(height: 12),
                      Container(
                        padding: const EdgeInsets.all(12),
                        decoration: BoxDecoration(
                          color: const Color(0xFF00F2FE).withValues(alpha: 0.08),
                          borderRadius: BorderRadius.circular(10),
                        ),
                        child: Row(
                          children: [
                            const Icon(Icons.router, color: Color(0xFF00F2FE), size: 20),
                            const SizedBox(width: 10),
                            Expanded(
                              child: Text(
                                'Bindet ausgehende Sockets strikt an 4G/5G Mobilfunk (TRANSPORT_CELLULAR) als root-freies Relay für Local-Only-AP & Telematik.',
                                style: TextStyle(color: Colors.white.withValues(alpha: 0.8), fontSize: 11),
                              ),
                            ),
                          ],
                        ),
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 2. OpenTrafficMap (C-ITS) & Waze Broadcast-Bridge Card (REQ-36)
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      const Row(
                        children: [
                          Icon(Icons.traffic, color: Color(0xFFFF6B00), size: 24),
                          SizedBox(width: 10),
                          Expanded(
                            child: Text(
                              'V2X OpenTrafficMap & Waze Broadcast-Bridge',
                              style: TextStyle(fontWeight: FontWeight.bold, fontSize: 15),
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 8),
                      SwitchListTile(
                        dense: true,
                        contentPadding: EdgeInsets.zero,
                        title: const Text('OpenTrafficMap C-ITS Schwarm-Uplink', style: TextStyle(fontSize: 13)),
                        subtitle: Text(
                          'Hochgeladen: ${v2x.uploadedCount} · Offline-Puffer: ${v2x.queuedCount}',
                          style: const TextStyle(fontSize: 11),
                        ),
                        value: v2x.otmEnabled,
                        onChanged: (val) => v2x.setOtmConfig(enabled: val),
                      ),
                      SwitchListTile(
                        dense: true,
                        contentPadding: EdgeInsets.zero,
                        title: const Text('Waze Broadcast-Bridge (Tasker / MacroDroid)', style: TextStyle(fontSize: 13)),
                        subtitle: Text(
                          'Intent bar.f0o.omb.ACTION_WAZE_REPORT · Waze: ${v2x.wazeInstalled ? "installiert" : "nicht gefunden"} · Gesendet: ${v2x.wazeTriggerCount}x',
                          style: TextStyle(
                            fontSize: 11,
                            color: v2x.wazeBroadcastEnabled ? const Color(0xFF00E676) : Colors.white70,
                          ),
                        ),
                        value: v2x.wazeBroadcastEnabled,
                        onChanged: (val) => v2x.setWazeBroadcastEnabled(val),
                      ),
                      Text(v2x.lastStatus, style: const TextStyle(fontSize: 11, color: Colors.white70)),
                      const SizedBox(height: 8),
                      Wrap(
                        spacing: 8,
                        children: [
                          OutlinedButton.icon(
                            onPressed: () => v2x.triggerWazeHazardReport('hazard', bypassCooldown: true),
                            icon: const Icon(Icons.sensors, size: 16),
                            label: const Text('Test-Broadcast senden'),
                          ),
                          if (v2x.wazeInstalled)
                            OutlinedButton.icon(
                              onPressed: () => v2x.openWazeApp(),
                              icon: const Icon(Icons.navigation, size: 16),
                              label: const Text('Waze öffnen'),
                            ),
                        ],
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 3. Traffic Statistics Card
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      const Text('Verkehrs- & Routing-Statistik', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 14)),
                      const SizedBox(height: 16),
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceAround,
                        children: [
                          _statItem(
                            label: 'Empfangen (RX)',
                            value: proxy.formatBytes(proxy.status.bytesRx),
                            icon: Icons.arrow_downward,
                            color: const Color(0xFF00E676),
                          ),
                          _statItem(
                            label: 'Gesendet (TX)',
                            value: proxy.formatBytes(proxy.status.bytesTx),
                            icon: Icons.arrow_upward,
                            color: const Color(0xFF00F2FE),
                          ),
                          _statItem(
                            label: 'Verbindungen',
                            value: '${proxy.status.activeConnections}',
                            icon: Icons.sync_alt,
                            color: const Color(0xFFFF6B00),
                          ),
                        ],
                      ),
                    ],
                  ),
                ),
              ),
            ],
          ),
        );
      },
    );
  }

  Widget _statItem({required String label, required String value, required IconData icon, required Color color}) {
    return Column(
      children: [
        Icon(icon, color: color, size: 20),
        const SizedBox(height: 6),
        Text(value, style: TextStyle(fontSize: 16, fontWeight: FontWeight.bold, color: color)),
        const SizedBox(height: 2),
        Text(label, style: const TextStyle(fontSize: 10, color: Colors.grey)),
      ],
    );
  }
}

// ---------------------------------------------------------------------------
// 3. In-App Self-Update Screen (GitHub Releases & Local Server)
// ---------------------------------------------------------------------------
class UpdateScreen extends StatefulWidget {
  final UpdateService updater;

  const UpdateScreen({super.key, required this.updater});

  @override
  State<UpdateScreen> createState() => _UpdateScreenState();
}

class _UpdateScreenState extends State<UpdateScreen> {
  final TextEditingController _urlCtrl = TextEditingController();

  @override
  void initState() {
    super.initState();
    _loadCustomUrl();
  }

  Future<void> _loadCustomUrl() async {
    final url = await widget.updater.getCustomServerUrl();
    _urlCtrl.text = url;
  }

  @override
  void dispose() {
    _urlCtrl.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return ListenableBuilder(
      listenable: widget.updater,
      builder: (context, _) {
        final info = widget.updater.availableUpdate;
        final isDownloading = widget.updater.isDownloading;

        return SingleChildScrollView(
          padding: const EdgeInsets.all(16),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Version Card
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Row(
                    children: [
                      ClipRRect(
                        borderRadius: BorderRadius.circular(12),
                        child: Image.asset(
                          'assets/images/logo.jpg',
                          width: 48,
                          height: 48,
                          fit: BoxFit.cover,
                          errorBuilder: (_, _, _) => const Icon(Icons.install_mobile, color: Color(0xFF00F2FE), size: 32),
                        ),
                      ),
                      const SizedBox(width: 16),
                      Column(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          const Text('Installierte App-Version', style: TextStyle(color: Colors.grey, fontSize: 12)),
                          Text(
                            'v${widget.updater.currentVersion}',
                            style: const TextStyle(fontSize: 20, fontWeight: FontWeight.bold, color: Colors.white),
                          ),
                          const SizedBox(height: 4),
                          Text(
                            widget.updater.statusMessage,
                            style: TextStyle(
                              fontSize: 11,
                              color: info?.isNewer == true ? const Color(0xFF00E676) : Colors.grey,
                            ),
                          ),
                        ],
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // Available Update Banner
              if (info != null && info.isNewer) ...[
                Card(
                  color: const Color(0xFF00E676).withValues(alpha: 0.12),
                  shape: RoundedRectangleBorder(
                    borderRadius: BorderRadius.circular(16),
                    side: const BorderSide(color: Color(0xFF00E676)),
                  ),
                  child: Padding(
                    padding: const EdgeInsets.all(16),
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        Row(
                          children: [
                            const Icon(Icons.new_releases, color: Color(0xFF00E676)),
                            const SizedBox(width: 8),
                            Text(
                              'Neues Update verfügbar: v${info.version}',
                              style: const TextStyle(fontWeight: FontWeight.bold, fontSize: 15, color: Color(0xFF00E676)),
                            ),
                          ],
                        ),
                        const SizedBox(height: 8),
                        Text(info.releaseNotes, style: const TextStyle(fontSize: 12, color: Colors.white70)),
                        const SizedBox(height: 16),
                        if (isDownloading) ...[
                          LinearProgressIndicator(
                            value: widget.updater.downloadProgress > 0 ? widget.updater.downloadProgress : null,
                            color: const Color(0xFF00E676),
                            backgroundColor: Colors.white12,
                          ),
                          const SizedBox(height: 8),
                          Text(
                            '${(widget.updater.downloadProgress * 100).toStringAsFixed(0)} % heruntergeladen',
                            style: const TextStyle(fontSize: 11, color: Colors.grey),
                          ),
                        ] else ...[
                          ElevatedButton.icon(
                            style: ElevatedButton.styleFrom(
                              backgroundColor: const Color(0xFF00E676),
                              foregroundColor: Colors.black,
                              minimumSize: const Size.fromHeight(44),
                            ),
                            onPressed: () => widget.updater.downloadAndInstall(info.downloadUrl),
                            icon: const Icon(Icons.download),
                            label: const Text('Herunterladen & Jetzt Installieren', style: TextStyle(fontWeight: FontWeight.bold)),
                          ),
                        ],
                      ],
                    ),
                  ),
                ),
                const SizedBox(height: 16),
              ],

              // Server Settings Card (Custom Local Server vs. GitHub)
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      const Text('Update-Quelle konfigurieren', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 14)),
                      const SizedBox(height: 8),
                      Text(
                        'Standardmäßig prüft die App automatisch die GitHub Releases von openmotorbridge. Du kannst hier auch die URL deines lokalen Homeservers (z. B. http://192.168.1.100:8080/app.apk oder .json) hinterlegen.',
                        style: TextStyle(color: Colors.white.withValues(alpha: 0.65), fontSize: 11),
                      ),
                      const SizedBox(height: 12),
                      TextField(
                        controller: _urlCtrl,
                        decoration: InputDecoration(
                          hintText: 'Leer lassen für GitHub Releases oder Server-URL eingeben',
                          hintStyle: const TextStyle(fontSize: 11, color: Colors.grey),
                          labelText: 'Lokaler Server URL (Optional)',
                          prefixIcon: const Icon(Icons.dns, size: 20),
                          border: OutlineInputBorder(borderRadius: BorderRadius.circular(10)),
                          isDense: true,
                        ),
                        onChanged: (val) => widget.updater.setCustomServerUrl(val),
                      ),
                      const SizedBox(height: 16),
                      ElevatedButton.icon(
                        style: ElevatedButton.styleFrom(
                          backgroundColor: const Color(0xFF00F2FE).withValues(alpha: 0.15),
                          foregroundColor: const Color(0xFF00F2FE),
                          minimumSize: const Size.fromHeight(42),
                        ),
                        onPressed: widget.updater.isChecking ? null : () => widget.updater.checkForUpdate(),
                        icon: widget.updater.isChecking
                            ? const SizedBox(width: 14, height: 14, child: CircularProgressIndicator(strokeWidth: 2))
                            : const Icon(Icons.refresh),
                        label: const Text('Jetzt nach Updates suchen'),
                      ),
                    ],
                  ),
                ),
              ),
            ],
          ),
        );
      },
    );
  }
}

// ---------------------------------------------------------------------------
// 4. Firmware & OTA Hub Screen (ESP32-S31, OMM Intercom, Front-Node, Radar)
// ---------------------------------------------------------------------------
class FirmwareScreen extends StatefulWidget {
  final FirmwareService firmware;
  final BleBridgeService ble;

  const FirmwareScreen({
    super.key,
    required this.firmware,
    required this.ble,
  });

  @override
  State<FirmwareScreen> createState() => _FirmwareScreenState();
}

class _FirmwareScreenState extends State<FirmwareScreen> {
  final TextEditingController _serverUrlCtrl = TextEditingController();
  final ScrollController _logScrollCtrl = ScrollController();
  bool _isOfflineCached = false;
  int _cachedSizeBytes = 0;

  @override
  void initState() {
    super.initState();
    _loadServerUrl();
    _checkCacheStatus();
  }

  Future<void> _loadServerUrl() async {
    final url = await widget.firmware.getFirmwareServerUrl();
    _serverUrlCtrl.text = url;
  }

  Future<void> _checkCacheStatus() async {
    final cached = await widget.firmware.isFirmwareCached(widget.firmware.selectedTarget);
    final size = await widget.firmware.getCachedFileSize(widget.firmware.selectedTarget);
    if (mounted) {
      setState(() {
        _isOfflineCached = cached;
        _cachedSizeBytes = size;
      });
    }
  }

  @override
  void dispose() {
    _serverUrlCtrl.dispose();
    _logScrollCtrl.dispose();
    super.dispose();
  }

  void _scrollToBottom() {
    WidgetsBinding.instance.addPostFrameCallback((_) {
      if (_logScrollCtrl.hasClients) {
        _logScrollCtrl.animateTo(
          _logScrollCtrl.position.maxScrollExtent,
          duration: const Duration(milliseconds: 200),
          curve: Curves.easeOut,
        );
      }
    });
  }

  @override
  Widget build(BuildContext context) {
    return ListenableBuilder(
      listenable: Listenable.merge([widget.firmware, widget.ble]),
      builder: (context, _) {
        _scrollToBottom();
        final fw = widget.firmware;
        final ble = widget.ble;
        final target = fw.selectedTarget;
        final isFlashing = fw.isFlashing;

        return SingleChildScrollView(
          padding: const EdgeInsets.all(16),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Header Banner
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Row(
                    children: [
                      Container(
                        padding: const EdgeInsets.all(10),
                        decoration: BoxDecoration(
                          color: const Color(0xFF00F2FE).withValues(alpha: 0.15),
                          borderRadius: BorderRadius.circular(12),
                        ),
                        child: const Icon(Icons.memory, color: Color(0xFF00F2FE), size: 28),
                      ),
                      const SizedBox(width: 14),
                      Expanded(
                        child: Column(
                          crossAxisAlignment: CrossAxisAlignment.start,
                          children: [
                            const Text(
                              'Smart Firmware & OTA Hub',
                              style: TextStyle(fontWeight: FontWeight.bold, fontSize: 16),
                            ),
                            const SizedBox(height: 2),
                            Text(
                              'Direktes High-Speed Flashen via Bluetooth Low Energy ohne Browser-Timeouts.',
                              style: TextStyle(color: Colors.white.withValues(alpha: 0.65), fontSize: 11),
                            ),
                          ],
                        ),
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // BLE Warning Banner if disconnected
              if (!ble.isConnected) ...[
                Container(
                  padding: const EdgeInsets.all(12),
                  decoration: BoxDecoration(
                    color: Colors.orangeAccent.withValues(alpha: 0.12),
                    borderRadius: BorderRadius.circular(12),
                    border: Border.all(color: Colors.orangeAccent.withValues(alpha: 0.4)),
                  ),
                  child: Row(
                    children: [
                      const Icon(Icons.bluetooth_searching, color: Colors.orangeAccent, size: 20),
                      const SizedBox(width: 10),
                      const Expanded(
                        child: Text(
                          'Motorrad nicht über BLE verbunden. Bitte zuerst im Tab "Cockpit" mit der Central Box verbinden.',
                          style: TextStyle(fontSize: 11, color: Colors.white70),
                        ),
                      ),
                    ],
                  ),
                ),
                const SizedBox(height: 16),
              ],

              // 1. Target Selector
              const Text('1. Zielknoten auswählen', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 14)),
              const SizedBox(height: 8),
              ...FirmwareTarget.values.map((t) {
                final isSelected = t == target;
                return Padding(
                  padding: const EdgeInsets.only(bottom: 8),
                  child: InkWell(
                    borderRadius: BorderRadius.circular(12),
                    onTap: isFlashing
                        ? null
                        : () {
                            fw.selectTarget(t);
                            _checkCacheStatus();
                          },
                    child: Container(
                      padding: const EdgeInsets.all(12),
                      decoration: BoxDecoration(
                        color: isSelected
                            ? const Color(0xFF00F2FE).withValues(alpha: 0.12)
                            : const Color(0xFF131B2E).withValues(alpha: 0.6),
                        borderRadius: BorderRadius.circular(12),
                        border: Border.all(
                          color: isSelected ? const Color(0xFF00F2FE) : Colors.white12,
                          width: isSelected ? 1.5 : 1.0,
                        ),
                      ),
                      child: Row(
                        children: [
                          Icon(
                            t == FirmwareTarget.ommIntercom
                                ? Icons.headset_mic
                                : (t == FirmwareTarget.frontNode
                                    ? Icons.speed
                                    : (t == FirmwareTarget.radarSubMcu ? Icons.radar : Icons.memory)),
                            color: isSelected ? const Color(0xFF00F2FE) : Colors.grey,
                            size: 24,
                          ),
                          const SizedBox(width: 12),
                          Expanded(
                            child: Column(
                              crossAxisAlignment: CrossAxisAlignment.start,
                              children: [
                                Row(
                                  mainAxisAlignment: MainAxisAlignment.spaceBetween,
                                  children: [
                                    Text(
                                      t.title,
                                      style: TextStyle(
                                        fontWeight: FontWeight.bold,
                                        fontSize: 13,
                                        color: isSelected ? Colors.white : Colors.white70,
                                      ),
                                    ),
                                    Text(
                                      t.defaultVersion,
                                      style: TextStyle(
                                        fontSize: 11,
                                        fontWeight: FontWeight.bold,
                                        color: isSelected ? const Color(0xFF00E676) : Colors.grey,
                                      ),
                                    ),
                                  ],
                                ),
                                const SizedBox(height: 2),
                                Text(
                                  t.subtitle,
                                  style: TextStyle(fontSize: 10, color: Colors.white.withValues(alpha: 0.5)),
                                ),
                              ],
                            ),
                          ),
                        ],
                      ),
                    ),
                  ),
                );
              }),

              const SizedBox(height: 16),

              // 2. Binary Source & Offline Caching Card
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      const Text('2. Firmware-Binärdatei & Offline-Cache', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 14)),
                      const SizedBox(height: 8),
                      Container(
                        padding: const EdgeInsets.all(10),
                        decoration: BoxDecoration(
                          color: Colors.white.withValues(alpha: 0.04),
                          borderRadius: BorderRadius.circular(8),
                        ),
                        child: Row(
                          children: [
                            Icon(
                              fw.customBinaryFile != null
                                  ? Icons.insert_drive_file
                                  : (_isOfflineCached ? Icons.check_circle : Icons.cloud_download),
                              color: fw.customBinaryFile != null
                                  ? const Color(0xFFFF6B00)
                                  : (_isOfflineCached ? const Color(0xFF00E676) : Colors.grey),
                              size: 20,
                            ),
                            const SizedBox(width: 10),
                            Expanded(
                              child: Column(
                                crossAxisAlignment: CrossAxisAlignment.start,
                                children: [
                                  Text(
                                    fw.customBinaryFile != null
                                        ? 'Manuelle Datei: ${fw.customBinaryFile!.path.split('/').last}'
                                        : (_isOfflineCached
                                            ? 'Offline im App-Speicher bereit (${(_cachedSizeBytes / 1024).toStringAsFixed(1)} kB)'
                                            : 'Nicht im Offline-Speicher (Server-Download erforderlich)'),
                                    style: const TextStyle(fontSize: 11, fontWeight: FontWeight.bold),
                                  ),
                                  Text(
                                    fw.customBinaryFile != null
                                        ? fw.customBinaryFile!.path
                                        : 'Datei: ${target.filename}',
                                    style: TextStyle(fontSize: 10, color: Colors.white.withValues(alpha: 0.5)),
                                    maxLines: 1,
                                    overflow: TextOverflow.ellipsis,
                                  ),
                                ],
                              ),
                            ),
                            if (fw.customBinaryFile != null)
                              IconButton(
                                icon: const Icon(Icons.close, size: 16, color: Colors.redAccent),
                                onPressed: () {
                                  fw.clearCustomBinary();
                                  _checkCacheStatus();
                                },
                              ),
                          ],
                        ),
                      ),
                      const SizedBox(height: 12),
                      Row(
                        children: [
                          Expanded(
                            child: ElevatedButton.icon(
                              style: ElevatedButton.styleFrom(
                                backgroundColor: const Color(0xFF00E676).withValues(alpha: 0.15),
                                foregroundColor: const Color(0xFF00E676),
                                padding: const EdgeInsets.symmetric(vertical: 10),
                              ),
                              onPressed: (isFlashing || fw.isDownloading)
                                  ? null
                                  : () async {
                                      final ok = await fw.downloadForOfflineUse(target);
                                      if (ok) _checkCacheStatus();
                                    },
                              icon: fw.isDownloading
                                  ? const SizedBox(width: 14, height: 14, child: CircularProgressIndicator(strokeWidth: 2))
                                  : const Icon(Icons.download_for_offline, size: 18),
                              label: const Text('Offline cachen (Garage)', style: TextStyle(fontSize: 11)),
                            ),
                          ),
                          const SizedBox(width: 8),
                          Expanded(
                            child: ElevatedButton.icon(
                              style: ElevatedButton.styleFrom(
                                backgroundColor: const Color(0xFF00F2FE).withValues(alpha: 0.15),
                                foregroundColor: const Color(0xFF00F2FE),
                                padding: const EdgeInsets.symmetric(vertical: 10),
                              ),
                              onPressed: isFlashing
                                  ? null
                                  : () async {
                                      await fw.pickCustomBinary();
                                      _checkCacheStatus();
                                    },
                              icon: const Icon(Icons.folder_open, size: 18),
                              label: const Text('Eigene .bin wählen', style: TextStyle(fontSize: 11)),
                            ),
                          ),
                        ],
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 3. Flash Execution Card
              Card(
                shape: RoundedRectangleBorder(
                  borderRadius: BorderRadius.circular(16),
                  side: BorderSide(
                    color: isFlashing ? const Color(0xFF00F2FE) : Colors.white12,
                    width: isFlashing ? 1.5 : 1.0,
                  ),
                ),
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Text('3. Flash- & OTA-Transfer', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 14)),
                          Container(
                            padding: const EdgeInsets.symmetric(horizontal: 8, vertical: 3),
                            decoration: BoxDecoration(
                              color: (isFlashing ? const Color(0xFF00F2FE) : (fw.status == OtaStatus.success ? const Color(0xFF00E676) : Colors.grey)).withValues(alpha: 0.2),
                              borderRadius: BorderRadius.circular(10),
                            ),
                            child: Text(
                              fw.status.name.toUpperCase(),
                              style: TextStyle(
                                fontSize: 10,
                                fontWeight: FontWeight.bold,
                                color: isFlashing ? const Color(0xFF00F2FE) : (fw.status == OtaStatus.success ? const Color(0xFF00E676) : Colors.grey),
                              ),
                            ),
                          ),
                        ],
                      ),
                      const SizedBox(height: 10),
                      Text(
                        fw.statusMessage,
                        style: TextStyle(
                          fontSize: 12,
                          color: fw.status == OtaStatus.failed ? Colors.redAccent : Colors.white70,
                        ),
                      ),
                      const SizedBox(height: 12),
                      if (isFlashing || fw.progress > 0) ...[
                        LinearProgressIndicator(
                          value: fw.progress > 0 ? fw.progress : null,
                          backgroundColor: Colors.white12,
                          color: const Color(0xFF00F2FE),
                          minHeight: 8,
                          borderRadius: BorderRadius.circular(4),
                        ),
                        const SizedBox(height: 8),
                        Row(
                          mainAxisAlignment: MainAxisAlignment.spaceBetween,
                          children: [
                            Text(
                              '${(fw.progress * 100).toStringAsFixed(0)} % abgeschlossen',
                              style: const TextStyle(fontSize: 11, color: Colors.grey),
                            ),
                            if (fw.speedText.isNotEmpty)
                              Text(
                                fw.speedText,
                                style: const TextStyle(fontSize: 11, color: Color(0xFF00E676), fontWeight: FontWeight.bold),
                              ),
                          ],
                        ),
                        const SizedBox(height: 12),
                      ],
                      ElevatedButton.icon(
                        style: ElevatedButton.styleFrom(
                          backgroundColor: ble.isConnected
                              ? const Color(0xFF00F2FE)
                              : Colors.grey.withValues(alpha: 0.3),
                          foregroundColor: Colors.black,
                          minimumSize: const Size.fromHeight(46),
                        ),
                        onPressed: (!ble.isConnected || isFlashing)
                            ? null
                            : () => fw.startFlash(ble: ble),
                        icon: isFlashing
                            ? const SizedBox(width: 16, height: 16, child: CircularProgressIndicator(strokeWidth: 2, color: Colors.black))
                            : const Icon(Icons.flash_on),
                        label: Text(
                          isFlashing
                              ? 'Flashe ${target.filename}...'
                              : '⚡ Firmware auf Motorrad flashen (OTA)',
                          style: const TextStyle(fontWeight: FontWeight.bold, fontSize: 13),
                        ),
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 4. Live Diagnostic Log Console
              Card(
                child: Padding(
                  padding: const EdgeInsets.all(16),
                  child: Column(
                    crossAxisAlignment: CrossAxisAlignment.start,
                    children: [
                      Row(
                        mainAxisAlignment: MainAxisAlignment.spaceBetween,
                        children: [
                          const Row(
                            children: [
                              Icon(Icons.terminal, size: 16, color: Color(0xFF00F2FE)),
                              SizedBox(width: 8),
                              Text('OTA Live-Diagnoselog', style: TextStyle(fontWeight: FontWeight.bold, fontSize: 13)),
                            ],
                          ),
                          TextButton(
                            onPressed: () => fw.clearLogs(),
                            child: const Text('Leeren', style: TextStyle(fontSize: 11, color: Colors.grey)),
                          ),
                        ],
                      ),
                      const SizedBox(height: 6),
                      Container(
                        height: 140,
                        width: double.infinity,
                        padding: const EdgeInsets.all(10),
                        decoration: BoxDecoration(
                          color: const Color(0xFF080C14),
                          borderRadius: BorderRadius.circular(10),
                          border: Border.all(color: Colors.white10),
                        ),
                        child: fw.logEntries.isEmpty
                            ? const Text('Keine Protokolle vorhanden.', style: TextStyle(color: Colors.grey, fontSize: 11))
                            : ListView.builder(
                                controller: _logScrollCtrl,
                                itemCount: fw.logEntries.length,
                                itemBuilder: (context, i) {
                                  final line = fw.logEntries[i];
                                  final isErr = line.contains('FEHLER') || line.contains('Abbruch');
                                  final isOk = line.contains('✓') || line.contains('🎉');
                                  return Padding(
                                    padding: const EdgeInsets.only(bottom: 2),
                                    child: Text(
                                      line,
                                      style: TextStyle(
                                        fontFamily: 'monospace',
                                        fontSize: 10,
                                        color: isErr
                                            ? Colors.redAccent
                                            : (isOk ? const Color(0xFF00E676) : Colors.white70),
                                      ),
                                    ),
                                  );
                                },
                              ),
                      ),
                    ],
                  ),
                ),
              ),

              const SizedBox(height: 16),

              // 5. Server URL Configuration Tile
              Card(
                child: ExpansionTile(
                  title: const Text('Update-Server Einstellungen', style: TextStyle(fontSize: 13, fontWeight: FontWeight.bold)),
                  leading: const Icon(Icons.settings, size: 20, color: Colors.grey),
                  childrenPadding: const EdgeInsets.all(16),
                  children: [
                    TextField(
                      controller: _serverUrlCtrl,
                      decoration: InputDecoration(
                        labelText: 'Firmware Server Basis-URL',
                        prefixIcon: const Icon(Icons.dns, size: 20),
                        border: OutlineInputBorder(borderRadius: BorderRadius.circular(10)),
                        isDense: true,
                      ),
                      onSubmitted: (val) => fw.setFirmwareServerUrl(val),
                    ),
                    const SizedBox(height: 10),
                    ElevatedButton(
                      style: ElevatedButton.styleFrom(minimumSize: const Size.fromHeight(38)),
                      onPressed: () => fw.setFirmwareServerUrl(_serverUrlCtrl.text),
                      child: const Text('URL speichern', style: TextStyle(fontSize: 12)),
                    ),
                  ],
                ),
              ),
            ],
          ),
        );
      },
    );
  }
}
