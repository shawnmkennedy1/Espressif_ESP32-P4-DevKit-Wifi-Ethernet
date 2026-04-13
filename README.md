# Espressif ESP32-P4-DevKit-Wifi-Ethernet
### Development for Guition JC-ESP32-P4-M3
**Platform:** VS Code + PlatformIO | **Framework:** Arduino / ESP-IDF Bridge

This project demonstrates the simultaneous operation of **Ethernet** (Internal MAC/External PHY) and **Wi-Fi** (via ESP32-C6 Coprocessor) on the Espressif ESP32-P4.

## Key Features
- **Dual-Stack Connectivity:** Simultaneous Ethernet and Wi-Fi initialization.
- **SDIO Coprocessor Handshake:** Managed reset and boot sequence for the onboard ESP32-C6.
- **Static IP Configuration:** Ethernet initialized with fixed networking parameters.
- **Async WiFi Scanning:** Capability to perform background SSID discovery while Ethernet is active.

## Output Preview
The following log shows the successful initialization of the P4-M3 hardware, the timed reset of the C6 coprocessor, and the subsequent WiFi scan results.

```text
--- Terminal on COM6 | 115200 8-N-1 ---
ESP-ROM:esp32p4-eco2-20240710
Build:Jul 10 2024
rst:0x1 (POWERON),boot:0xf (SPI_FAST_FLASH_BOOT)
entry 0x4ff29ed0

--- KENNEDY LAB: P4-M3 DUAL STACK (WIFI + ETH) ---
Action: Resetting C6 (Pin 26 LOW)...
Action: Waking C6 (Pin 26 HIGH)...
Waiting 4 seconds for C6 slave firmware...

Starting Ethernet with Static IP...
ETH Started

Attempting WiFi.mode(WIFI_STA)...
WiFi Initialized! Starting scan...

[ETH: OFFLINE] Scanning WiFi...
WiFi Success! Found 5 networks:
  1: Yeshua         (-52 dBm)
  2: TMOBILE-DAE6   (-87 dBm)
  3: Eliasfamilia   (-89 dBm)
  4: SETUP-01A7     (-89 dBm)
  5: Jtmg2          (-95 dBm)
