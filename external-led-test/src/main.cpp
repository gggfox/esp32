#include <Arduino.h>

#define LED_PIN 4  // External LED on GPIO 4

void setup() {
    Serial.begin(115200);
    pinMode(LED_PIN, OUTPUT);
    Serial.println("External LED Test - GPIO 4");
    Serial.println("Blinking every 1 second...");
}

void loop() {
    digitalWrite(LED_PIN, HIGH);
    Serial.println("LED ON");
    delay(1000);
    
    digitalWrite(LED_PIN, LOW);
    Serial.println("LED OFF");
    delay(1000);
}
