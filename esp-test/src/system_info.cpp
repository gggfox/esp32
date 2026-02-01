#include <Arduino.h>
#include <WiFi.h>
#include "system_info.h"

void printSystemInfo() {
    Serial.println("[SYSTEM INFO]");
    
    // Board/Platform information
    Serial.println("--- Board Configuration ---");
    #ifdef ARDUINO_BOARD
    Serial.print("Board: ");
    Serial.println(ARDUINO_BOARD);
    #else
    Serial.println("Board: esp32dev (PlatformIO)");
    #endif
    
    Serial.print("Arduino Core Version: ");
    Serial.print(ESP_ARDUINO_VERSION_MAJOR);
    Serial.print(".");
    Serial.print(ESP_ARDUINO_VERSION_MINOR);
    Serial.print(".");
    Serial.println(ESP_ARDUINO_VERSION_PATCH);
    
    // Chip information
    Serial.println("--- Chip Information ---");
    Serial.print("Chip Model: ");
    Serial.println(ESP.getChipModel());
    
    Serial.print("Chip Revision: ");
    Serial.println(ESP.getChipRevision());
    
    Serial.print("CPU Cores: ");
    Serial.println(ESP.getChipCores());
    
    Serial.print("CPU Frequency: ");
    Serial.print(ESP.getCpuFreqMHz());
    Serial.println(" MHz");
    
    // Memory information
    Serial.println("--- Memory ---");
    Serial.print("Flash Size: ");
    Serial.print(ESP.getFlashChipSize() / (1024 * 1024));
    Serial.println(" MB");
    
    Serial.print("Flash Speed: ");
    Serial.print(ESP.getFlashChipSpeed() / 1000000);
    Serial.println(" MHz");
    
    Serial.print("Free Heap: ");
    Serial.print(ESP.getFreeHeap());
    Serial.println(" bytes");
    
    Serial.print("Min Free Heap: ");
    Serial.print(ESP.getMinFreeHeap());
    Serial.println(" bytes");
    
    // SDK/Framework versions
    Serial.println("--- SDK/Framework ---");
    Serial.print("ESP-IDF Version: ");
    Serial.println(ESP.getSdkVersion());
    
    // MAC Address
    Serial.println("--- Network ---");
    Serial.print("MAC Address: ");
    Serial.println(WiFi.macAddress());
    
    Serial.println();
}
