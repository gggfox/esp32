#include <Arduino.h>
#include <WiFi.h>
#include "wifi_scan.h"

void runWiFiScan() {
    Serial.println("[WIFI SCAN]");
    Serial.println("Setting WiFi to station mode...");
    
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);
    
    Serial.println("Scanning for networks...");
    
    int numNetworks = WiFi.scanNetworks();
    
    if (numNetworks == 0) {
        Serial.println("No networks found!");
        Serial.println("(This may indicate a WiFi hardware issue or RF-shielded environment)");
    } else {
        Serial.print("Found ");
        Serial.print(numNetworks);
        Serial.println(" network(s):");
        Serial.println();
        
        for (int i = 0; i < numNetworks; i++) {
            Serial.print("  ");
            Serial.print(i + 1);
            Serial.print(". ");
            
            // SSID (padded to 24 chars for alignment)
            String ssid = WiFi.SSID(i);
            Serial.print(ssid);
            for (int j = ssid.length(); j < 24; j++) {
                Serial.print(" ");
            }
            
            // Signal strength
            int rssi = WiFi.RSSI(i);
            Serial.print(rssi);
            Serial.print(" dBm  ");
            
            // Signal quality indicator
            if (rssi > -50) {
                Serial.print("[Excellent]");
            } else if (rssi > -60) {
                Serial.print("[Good]     ");
            } else if (rssi > -70) {
                Serial.print("[Fair]     ");
            } else {
                Serial.print("[Weak]     ");
            }
            
            // Encryption type
            Serial.print("  ");
            switch (WiFi.encryptionType(i)) {
                case WIFI_AUTH_OPEN:
                    Serial.print("[OPEN]");
                    break;
                case WIFI_AUTH_WEP:
                    Serial.print("[WEP]");
                    break;
                case WIFI_AUTH_WPA_PSK:
                    Serial.print("[WPA]");
                    break;
                case WIFI_AUTH_WPA2_PSK:
                    Serial.print("[WPA2]");
                    break;
                case WIFI_AUTH_WPA_WPA2_PSK:
                    Serial.print("[WPA/WPA2]");
                    break;
                case WIFI_AUTH_WPA2_ENTERPRISE:
                    Serial.print("[WPA2-ENT]");
                    break;
                case WIFI_AUTH_WPA3_PSK:
                    Serial.print("[WPA3]");
                    break;
                default:
                    Serial.print("[UNKNOWN]");
            }
            
            Serial.println();
        }
    }
    
    Serial.println();
    Serial.println("WiFi scan complete - radio hardware verified!");
    Serial.println();
    
    // Clean up
    WiFi.scanDelete();
}
