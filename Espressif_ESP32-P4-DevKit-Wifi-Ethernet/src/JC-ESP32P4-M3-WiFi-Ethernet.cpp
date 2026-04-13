#include <Arduino.h>
#include <WiFi.h>
#include <ETH.h>

// Pin 26 is the C6 Enable/Reset pin for synchronization
#define C6_EN 26 

// Static IP Configuration
IPAddress local_IP(192, 168, 1, 200);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);
IPAddress dns(8, 8, 8, 8);

static bool eth_connected = false;

// Event handler for Network status
void NetworkEvent(WiFiEvent_t event) {
    switch (event) {
        case ARDUINO_EVENT_ETH_START:
            Serial0.println("ETH Started");
            break;
        case ARDUINO_EVENT_ETH_CONNECTED:
            Serial0.println("ETH Connected");
            break;
        case ARDUINO_EVENT_ETH_GOT_IP:
            Serial0.print("ETH MAC: ");
            Serial0.print(ETH.macAddress());
            Serial0.print(", Static IPv4: ");
            Serial0.print(ETH.localIP());
            if (ETH.fullDuplex()) {
                Serial0.print(", FULL_DUPLEX");
            }
            Serial0.print(", ");
            Serial0.print(ETH.linkSpeed());
            Serial0.println("Mbps");
            eth_connected = true;
            break;
        case ARDUINO_EVENT_ETH_DISCONNECTED:
            Serial0.println("ETH Disconnected");
            eth_connected = false;
            break;
        default:
            break;
    }
}

void setup() {
    // Using Serial0 for the hardware UART bridge
    Serial0.begin(115200);
    delay(3000); 
    
    Serial0.println("\n--- KENNEDY LAB: P4-M3 DUAL STACK (WIFI + ETH) ---");

    // Step 1: Manual Hardware Reset of the C6 (Shawn's Sync Fix)
    pinMode(C6_EN, OUTPUT);
    Serial0.println("Action: Resetting C6 (Pin 26 LOW)...");
    digitalWrite(C6_EN, LOW);
    delay(1000); 
    
    Serial0.println("Action: Waking C6 (Pin 26 HIGH)...");
    digitalWrite(C6_EN, HIGH);
    
    // Crucial wait for C6 internal boot/SDIO handshaking
    Serial0.println("Waiting 4 seconds for C6 slave firmware...");
    delay(4000); 

    // Step 2: Initialize Networking
    WiFi.onEvent(NetworkEvent);
    
    Serial0.println("Starting Ethernet with Static IP...");
    ETH.begin(); 
    ETH.config(local_IP, gateway, subnet, dns); // Apply static settings

    Serial0.println("Attempting WiFi.mode(WIFI_STA)...");
    WiFi.mode(WIFI_STA);
    
    Serial0.println("WiFi Initialized! Starting scan...");
    WiFi.disconnect();
}

void loop() {
    if (eth_connected) {
        Serial0.print("[ETH: ONLINE] ");
    } else {
        Serial0.print("[ETH: OFFLINE] ");
    }

    Serial0.println("Scanning WiFi...");
    int n = WiFi.scanNetworks();
    
    if (n == -1) {
        Serial0.println("WiFi Scan failed: RPC/SDIO Bridge Error.");
    } else if (n == 0) {
        Serial0.println("No WiFi networks found.");
    } else {
        Serial0.printf("WiFi Success! Found %d networks:\n", n);
        for (int i = 0; i < n; ++i) {
            Serial0.printf("  %d: %s (%d dBm)\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i));
        }
    }
    
    WiFi.scanDelete();
    delay(10000); 
}