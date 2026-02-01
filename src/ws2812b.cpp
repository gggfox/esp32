#include <Arduino.h>
#include "ws2812b.h"

// LED array
CRGB leds[NUM_LEDS];

// Current effect state
static LedEffect currentEffect = EFFECT_OFF;
static uint8_t effectHue = 0;
static uint8_t breathBrightness = 0;
static int8_t breathDirection = 1;
static int wipeIndex = 0;

void initLedStrip() {
    Serial.println("[WS2812B] Initializing LED strip...");
    Serial.print("  Pin: GPIO ");
    Serial.println(WS2812B_PIN);
    Serial.print("  LEDs: ");
    Serial.println(NUM_LEDS);
    
    // Initialize FastLED
    FastLED.addLeds<LED_TYPE, WS2812B_PIN, COLOR_ORDER>(leds, NUM_LEDS);
    FastLED.setBrightness(BRIGHTNESS);
    
    // Clear all LEDs
    clearStrip();
    
    Serial.println("[WS2812B] LED strip initialized!");
    Serial.println();
}

void setAllColor(CRGB color) {
    for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = color;
    }
    FastLED.show();
}

void clearStrip() {
    setAllColor(CRGB::Black);
}

void rainbowEffect() {
    // Fill with rainbow colors that shift over time
    for (int i = 0; i < NUM_LEDS; i++) {
        leds[i] = CHSV(effectHue + (i * 256 / NUM_LEDS), 255, 255);
    }
    FastLED.show();
    effectHue++;
}

void colorWipe(CRGB color, int wait) {
    static unsigned long lastUpdate = 0;
    static CRGB wipeColor = CRGB::Black;
    
    // Update color if changed
    if (color != wipeColor) {
        wipeColor = color;
        wipeIndex = 0;
    }
    
    unsigned long now = millis();
    if (now - lastUpdate >= wait) {
        lastUpdate = now;
        
        if (wipeIndex < NUM_LEDS) {
            leds[wipeIndex] = wipeColor;
            FastLED.show();
            wipeIndex++;
        } else {
            // Reset for next wipe
            wipeIndex = 0;
            clearStrip();
        }
    }
}

void breathingEffect(CRGB color) {
    static unsigned long lastUpdate = 0;
    unsigned long now = millis();
    
    if (now - lastUpdate >= 10) {
        lastUpdate = now;
        
        // Update brightness
        breathBrightness += breathDirection * 2;
        
        // Reverse direction at limits
        if (breathBrightness >= 250) {
            breathDirection = -1;
        } else if (breathBrightness <= 5) {
            breathDirection = 1;
        }
        
        // Apply color with current brightness
        CRGB dimmedColor = color;
        dimmedColor.nscale8(breathBrightness);
        
        for (int i = 0; i < NUM_LEDS; i++) {
            leds[i] = dimmedColor;
        }
        FastLED.show();
    }
}

void runLedStripDemo() {
    Serial.println("[WS2812B] Running demo...");
    
    // Red
    Serial.println("  Solid Red");
    setAllColor(CRGB::Red);
    delay(1000);
    
    // Green
    Serial.println("  Solid Green");
    setAllColor(CRGB::Green);
    delay(1000);
    
    // Blue
    Serial.println("  Solid Blue");
    setAllColor(CRGB::Blue);
    delay(1000);
    
    // Rainbow for 3 seconds
    Serial.println("  Rainbow");
    unsigned long start = millis();
    while (millis() - start < 3000) {
        rainbowEffect();
        delay(20);
    }
    
    // Clear
    clearStrip();
    Serial.println("[WS2812B] Demo complete!");
    Serial.println();
}

void setCurrentEffect(LedEffect effect) {
    currentEffect = effect;
    
    // Reset effect state when changing
    effectHue = 0;
    breathBrightness = 0;
    breathDirection = 1;
    wipeIndex = 0;
    
    // If turning off, clear immediately
    if (effect == EFFECT_OFF) {
        clearStrip();
    }
}

void updateLedEffect(LedEffect effect) {
    switch (effect) {
        case EFFECT_OFF:
            // Already cleared in setCurrentEffect
            break;
            
        case EFFECT_SOLID_RED:
            setAllColor(CRGB::Red);
            break;
            
        case EFFECT_SOLID_GREEN:
            setAllColor(CRGB::Green);
            break;
            
        case EFFECT_SOLID_BLUE:
            setAllColor(CRGB::Blue);
            break;
            
        case EFFECT_RAINBOW:
            rainbowEffect();
            break;
            
        case EFFECT_BREATHING:
            breathingEffect(CRGB::Blue);
            break;
            
        case EFFECT_COLOR_WIPE:
            colorWipe(CRGB::Green, 10);
            break;
    }
}
