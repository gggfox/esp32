#include <Arduino.h>
#include "led_test.h"

void runLedTest(int ledPin) {
    Serial.println("[LED TEST]");
    Serial.print("Blinking LED on GPIO ");
    Serial.print(ledPin);
    Serial.println("...");
    
    // Blink sequence to confirm LED works
    for (int i = 0; i < 3; i++) {
        digitalWrite(ledPin, HIGH);
        Serial.print("LED: ON");
        delay(300);
        digitalWrite(ledPin, LOW);
        Serial.print(" -> OFF");
        delay(300);
        if (i < 2) Serial.print(" -> ");
    }
    
    Serial.println();
    Serial.println("LED test complete (visual confirmation required)");
    Serial.println();
}
