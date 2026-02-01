#include <Arduino.h>
#include "utils.h"
#include "ws2812b.h"

// Current effect being displayed
static LedEffect currentEffect = EFFECT_OFF;

void printCommands() {
    Serial.println("LED Strip Commands:");
    Serial.println("  r - Rainbow effect");
    Serial.println("  b - Breathing effect (blue)");
    Serial.println("  w - Color wipe (green)");
    Serial.println("  p - Ping pong effect (red)");
    Serial.println("  0 - Turn off");
    Serial.println("  1 - Solid red");
    Serial.println("  2 - Solid green");
    Serial.println("  3 - Solid blue");
    Serial.println("  d - Run demo");
    Serial.println("  ? - Show this help");
    Serial.println();
}

void setup() {
    // Initialize serial communication
    Serial.begin(115200);
    delay(1000);  // Wait for serial to initialize
    
    // Print header
    printSeparator();
    Serial.println("     ESP32 WS2812B LED CONTROLLER");
    printSeparator();
    Serial.println();
    
    // Initialize WS2812B LED strip
    initLedStrip();
    
    // Skip demo for now (uncomment to enable)
    // runLedStripDemo();
    
    // Print completion message
    Serial.println();
    printSeparator();
    Serial.println("Setup complete! LED strip ready.");
    printSeparator();
    Serial.println();
    
    printCommands();
    
    // Start with LEDs off
    currentEffect = EFFECT_OFF;
    setCurrentEffect(currentEffect);
    Serial.println("Ready. Press '?' for commands.");
}

void loop() {
    // Update LED effect (non-blocking)
    updateLedEffect(currentEffect);
    
    // Handle serial commands
    while (Serial.available()) {
        char c = Serial.read();
        
        switch (c) {
            case 'r':
            case 'R':
                Serial.println("Effect: Rainbow");
                currentEffect = EFFECT_RAINBOW;
                setCurrentEffect(currentEffect);
                break;
                
            case 'b':
            case 'B':
                Serial.println("Effect: Breathing (blue)");
                currentEffect = EFFECT_BREATHING;
                setCurrentEffect(currentEffect);
                break;
                
            case 'w':
            case 'W':
                Serial.println("Effect: Color Wipe (green)");
                currentEffect = EFFECT_COLOR_WIPE;
                setCurrentEffect(currentEffect);
                break;
                
            case 'p':
            case 'P':
                Serial.println("Effect: Ping Pong (red)");
                currentEffect = EFFECT_PING_PONG;
                setCurrentEffect(currentEffect);
                break;
                
            case '0':
                Serial.println("LEDs: OFF");
                currentEffect = EFFECT_OFF;
                setCurrentEffect(currentEffect);
                break;
                
            case '1':
                Serial.println("Color: Solid Red");
                currentEffect = EFFECT_SOLID_RED;
                setCurrentEffect(currentEffect);
                break;
                
            case '2':
                Serial.println("Color: Solid Green");
                currentEffect = EFFECT_SOLID_GREEN;
                setCurrentEffect(currentEffect);
                break;
                
            case '3':
                Serial.println("Color: Solid Blue");
                currentEffect = EFFECT_SOLID_BLUE;
                setCurrentEffect(currentEffect);
                break;
                
            case 'd':
            case 'D':
                Serial.println("Running demo...");
                runLedStripDemo();
                currentEffect = EFFECT_OFF;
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
    
    // Small delay to prevent watchdog issues
    delay(10);
}
