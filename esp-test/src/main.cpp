#include <Arduino.h>
#include <WiFi.h>
#include "utils.h"
#include "system_info.h"
#include "wifi_scan.h"
#include "led_test.h"

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    delay(1000);  // Wait for serial to initialize
    
    // Print header
    printSeparator();
    Serial.println("     ESP32 DIAGNOSTIC TEST");
    printSeparator();
    Serial.println();
    
    // Configure built-in LED
    pinMode(LED_PIN, OUTPUT);
    
    // Run diagnostic tests
    printSystemInfo();
    runLedTest();
    runWiFiScan();
    
    // Print completion message
    Serial.println();
    printSeparator();
    Serial.println("All tests completed!");
    Serial.println("LED will continue blinking. Serial echo active.");
    printSeparator();
    Serial.println();
    
    Serial.println("Type 'info' to reprint system info, 'help' for commands");
}

// Buffer for serial commands
String serialBuffer = "";

void processCommand(String cmd) {
    cmd.trim();
    cmd.toLowerCase();
    
    if (cmd == "info" || cmd == "i") {
        Serial.println();
        printSystemInfo();
    } else if (cmd == "help" || cmd == "h" || cmd == "?") {
        Serial.println();
        Serial.println("[COMMANDS]");
        Serial.println("  info, i  - Print system information");
        Serial.println("  help, h  - Show this help");
        Serial.println();
    } else if (cmd.length() > 0) {
        Serial.print("Unknown command: ");
        Serial.println(cmd);
        Serial.println("Type 'help' for available commands");
    }
}

void loop() {
    // Blink the built-in LED
    static unsigned long lastBlink = 0;
    static bool ledState = false;
    
    if (millis() - lastBlink >= 500) {
        lastBlink = millis();
        ledState = !ledState;
        digitalWrite(LED_PIN, ledState ? HIGH : LOW);
    }
    
    // Handle serial input with command processing
    while (Serial.available()) {
        char c = Serial.read();
        Serial.print(c);  // Echo
        
        if (c == '\n' || c == '\r') {
            if (serialBuffer.length() > 0) {
                processCommand(serialBuffer);
                serialBuffer = "";
            }
        } else {
            serialBuffer += c;
        }
    }
    
    delay(10);
}
