#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "neopixel.h"
#include "web_controller.h"

// Button state variables
static bool lastButtonState = HIGH;  // HIGH when not pressed (pull-up)
static unsigned long lastDebounceTime = 0;
static bool buttonPressed = false;

// WiFi reconnection tracking
static int wifiReconnectAttempts = 0;
static bool webServerStarted = false;
static const int MAX_RECONNECT_ATTEMPTS = 3;

// Function to print a separator line
void printSeparator() {
    Serial.println("========================================");
}

// Connect to WiFi network
void connectWiFi() {
    Serial.println("[WiFi] Connecting to WiFi...");
    Serial.print("[WiFi] SSID: ");
    Serial.println(WIFI_SSID);
    
    WiFi.mode(WIFI_STA);
    
    // Set maximum TX power for better signal strength
    WiFi.setTxPower(WIFI_POWER_19_5dBm);
    Serial.println("[WiFi] TX Power set to maximum (19.5 dBm)");
    
    // Configure static IP if enabled (improves connection stability)
    #ifdef USE_STATIC_IP
    IPAddress local_IP(STATIC_IP_ADDR);
    IPAddress gateway(GATEWAY_ADDR);
    IPAddress subnet(SUBNET_MASK);
    IPAddress dns(DNS_ADDR);
    if (!WiFi.config(local_IP, gateway, subnet, dns)) {
        Serial.println("[WiFi] Static IP configuration failed!");
    } else {
        Serial.print("[WiFi] Static IP configured: ");
        Serial.println(local_IP);
    }
    #endif
    
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    
    // Disable WiFi power saving for better responsiveness
    WiFi.setSleep(false);
    Serial.println("[WiFi] Power saving disabled");
    
    int attempts = 0;
    while (WiFi.status() != WL_CONNECTED && attempts < 30) {
        delay(500);
        Serial.print(".");
        attempts++;
    }
    Serial.println();
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("[WiFi] Connected!");
        Serial.print("[WiFi] IP Address: ");
        Serial.println(WiFi.localIP());
        Serial.print("[WiFi] Signal Strength: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
        Serial.print("[WiFi] Channel: ");
        Serial.println(WiFi.channel());
    } else {
        Serial.println("[WiFi] Connection failed!");
        Serial.println("[WiFi] Running in offline mode (button control only)");
    }
    Serial.println();
}

// Initialize the physical button
void initButton() {
    Serial.println("[Button] Initializing button...");
    Serial.print("[Button] Pin: GPIO ");
    Serial.println(BUTTON_PIN);
    
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    
    Serial.println("[Button] Button initialized!");
    Serial.println("[Button] Press button to cycle through effects");
    Serial.println();
}

// Check button state with debouncing
void checkButton() {
    bool currentState = digitalRead(BUTTON_PIN);
    
    // Check if button state changed
    if (currentState != lastButtonState) {
        lastDebounceTime = millis();
    }
    
    // If enough time has passed, update the button state
    if ((millis() - lastDebounceTime) > DEBOUNCE_MS) {
        // Button is pressed (LOW due to pull-up) and wasn't pressed before
        if (currentState == LOW && !buttonPressed) {
            buttonPressed = true;
            Serial.println("[Button] Button pressed - cycling effect");
            nextEffect();
        }
        // Button released
        else if (currentState == HIGH && buttonPressed) {
            buttonPressed = false;
        }
    }
    
    lastButtonState = currentState;
}

void printCommands() {
    Serial.println("Available Commands (Serial):");
    Serial.println("  r - Rainbow effect");
    Serial.println("  b - Breathing effect");
    Serial.println("  w - Color wipe effect");
    Serial.println("  p - Ping pong effect");
    Serial.println("  1 - Solid red");
    Serial.println("  2 - Solid green");
    Serial.println("  3 - Solid blue");
    Serial.println("  0 - Turn off");
    Serial.println("  n - Next effect");
    Serial.println("  ? - Show this help");
    Serial.println();
}

// Handle serial commands for debugging
void handleSerialCommands() {
    while (Serial.available()) {
        char c = Serial.read();
        
        switch (c) {
            case 'r':
            case 'R':
                Serial.println("Effect: Rainbow");
                setCurrentEffect(EFFECT_RAINBOW);
                break;
                
            case 'b':
            case 'B':
                Serial.println("Effect: Breathing");
                setCurrentEffect(EFFECT_BREATHING);
                break;
                
            case 'w':
            case 'W':
                Serial.println("Effect: Color Wipe");
                setCurrentEffect(EFFECT_COLOR_WIPE);
                break;
                
            case 'p':
            case 'P':
                Serial.println("Effect: Ping Pong");
                setCurrentEffect(EFFECT_PING_PONG);
                break;
                
            case '0':
                Serial.println("LEDs: OFF");
                setCurrentEffect(EFFECT_OFF);
                break;
                
            case '1':
                Serial.println("Color: Solid Red");
                setCurrentEffect(EFFECT_SOLID_RED);
                break;
                
            case '2':
                Serial.println("Color: Solid Green");
                setCurrentEffect(EFFECT_SOLID_GREEN);
                break;
                
            case '3':
                Serial.println("Color: Solid Blue");
                setCurrentEffect(EFFECT_SOLID_BLUE);
                break;
                
            case 'n':
            case 'N':
                Serial.println("Next effect");
                nextEffect();
                break;
                
            case '?':
            case 'h':
            case 'H':
                printCommands();
                break;
                
            case '\n':
            case '\r':
                // Ignore newlines
                break;
                
            default:
                Serial.print("Unknown command: ");
                Serial.println(c);
                Serial.println("Press '?' for help");
                break;
        }
    }
}

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    delay(1000);  // Wait for serial to initialize
    
    // Print header
    printSeparator();
    Serial.println("   ESP32 NEOPIXEL WEB CONTROLLER");
    printSeparator();
    Serial.println();
    
    // Initialize NeoPixel strip
    initNeoPixel();
    
    // Initialize button
    initButton();
    
    // Connect to WiFi
    connectWiFi();
    
    // Start web server (only if WiFi connected)
    if (WiFi.status() == WL_CONNECTED) {
        initWebServer();
        webServerStarted = true;
    }
    
    // Print completion message
    printSeparator();
    Serial.println("Setup complete!");
    printSeparator();
    Serial.println();
    
    printCommands();
    
    // Set default effect to Rainbow
    Serial.println("Starting with Rainbow effect (default)");
    setCurrentEffect(EFFECT_RAINBOW);
    
    Serial.println();
    Serial.println("Ready! Use web interface, button, or serial commands.");
    if (WiFi.status() == WL_CONNECTED) {
        Serial.print("Web interface: http://");
        Serial.println(WiFi.localIP());
    }
    Serial.println();
}

void loop() {
    // Check physical button
    checkButton();
    
    // Handle serial commands
    handleSerialCommands();
    
    // Check WiFi status and reconnect if needed
    static unsigned long lastWiFiCheck = 0;
    static unsigned long lastReconnectAttempt = 0;
    
    if (millis() - lastWiFiCheck > 2000) {  // Check every 2 seconds
        lastWiFiCheck = millis();
        
        if (WiFi.status() != WL_CONNECTED) {
            // Only attempt reconnect every 5 seconds to avoid flooding
            if (millis() - lastReconnectAttempt > 5000) {
                lastReconnectAttempt = millis();
                wifiReconnectAttempts++;
                
                Serial.print("[WiFi] Connection lost! Attempt ");
                Serial.print(wifiReconnectAttempts);
                Serial.print("/");
                Serial.println(MAX_RECONNECT_ATTEMPTS);
                
                if (wifiReconnectAttempts <= MAX_RECONNECT_ATTEMPTS) {
                    // Simple reconnect attempt
                    WiFi.reconnect();
                } else {
                    // Full WiFi restart after max attempts
                    Serial.println("[WiFi] Max attempts reached, performing full restart...");
                    WiFi.disconnect(true);  // Disconnect and clear credentials
                    delay(1000);
                    connectWiFi();  // Full reconnection
                    
                    // Restart web server if reconnected
                    if (WiFi.status() == WL_CONNECTED && !webServerStarted) {
                        initWebServer();
                        webServerStarted = true;
                    }
                    wifiReconnectAttempts = 0;
                }
            }
        } else {
            // Connection restored
            if (wifiReconnectAttempts > 0) {
                Serial.println("[WiFi] Connection restored!");
                Serial.print("[WiFi] IP Address: ");
                Serial.println(WiFi.localIP());
                wifiReconnectAttempts = 0;
                
                // Start web server if not already started
                if (!webServerStarted) {
                    initWebServer();
                    webServerStarted = true;
                }
            }
        }
    }
    
    // Periodic status printing for debugging
    static unsigned long lastStatusPrint = 0;
    if (millis() - lastStatusPrint > 30000) {  // Every 30 seconds
        lastStatusPrint = millis();
        Serial.print("[Status] IP: ");
        Serial.print(WiFi.localIP());
        Serial.print(" | RSSI: ");
        Serial.print(WiFi.RSSI());
        Serial.println(" dBm");
    }
    
    // Handle web server requests (if WiFi connected)
    if (WiFi.status() == WL_CONNECTED) {
        handleWebServer();
    }
    
    // Update LED effect (non-blocking)
    updateLedEffect();
    
    // Small delay to prevent watchdog issues
    delay(1);
}
