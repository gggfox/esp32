#include <Arduino.h>
#include "ws2812b.h"

// FastLED LED array
CRGB leds[NUM_LEDS];

// Current effect state
static LedEffect currentEffect = EFFECT_OFF;
static uint8_t effectHue = 0;
static uint8_t breathBrightness = 0;
static int8_t breathDirection = 1;
static int wipeIndex = 0;
static int pingPongIndex = 0;
static int8_t pingPongDirection = 1;  // 1 = forward, -1 = backward

// Global brightness scale (0-255)
static uint8_t globalBrightness = BRIGHTNESS;

// Helper: Scale a color by brightness (for effects that need local brightness control)
CRGB applyBrightness(CRGB color, uint8_t brightness) {
    CRGB result = color;
    result.nscale8(brightness);
    return result;
}

// Helper: Convert HSV to RGB using FastLED's native CHSV
CRGB hsvToRgb(uint8_t h, uint8_t s, uint8_t v) {
    return CHSV(h, s, v);
}

void initLedStrip() {
    Serial.println("[WS2812B] Initializing LED strip (FastLED)...");
    Serial.print("  Pin: GPIO ");
    Serial.println(WS2812B_PIN);
    Serial.print("  LEDs: ");
    Serial.println(NUM_LEDS);
    Serial.print("  Brightness: ");
    Serial.println(globalBrightness);
    
    // Initialize FastLED
    FastLED.addLeds<WS2812B, WS2812B_PIN, GRB>(leds, NUM_LEDS);
    FastLED.setBrightness(globalBrightness);
    
    // Clear all LEDs
    clearStrip();
    
    Serial.println("[WS2812B] LED strip initialized!");
    Serial.println();
}

void setAllColor(uint8_t r, uint8_t g, uint8_t b) {
    setAllColor(CRGB(r, g, b));
}

void setAllColor(CRGB color) {
    fill_solid(leds, NUM_LEDS, color);
    FastLED.show();
}

void clearStrip() {
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
}

void rainbowEffect() {
    static unsigned long lastUpdate = 0;
    unsigned long now = millis();
    
    if (now - lastUpdate >= 20) {  // Update every 20ms (50 FPS)
        lastUpdate = now;
        
        // Fill with rainbow colors that shift over time
        fill_rainbow(leds, NUM_LEDS, effectHue, 256 / NUM_LEDS);
        FastLED.show();
        effectHue++;
    }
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
        
        // Apply color with current breath brightness
        CRGB dimmedColor = applyBrightness(color, breathBrightness);
        fill_solid(leds, NUM_LEDS, dimmedColor);
        FastLED.show();
    }
}

void pingPongEffect(CRGB color, int speed) {
    static unsigned long lastUpdate = 0;
    unsigned long now = millis();
    
    if (now - lastUpdate >= speed) {
        lastUpdate = now;
        
        // Clear previous LED
        leds[pingPongIndex] = CRGB::Black;
        
        // Move to next position
        pingPongIndex += pingPongDirection;
        
        // Bounce at ends
        if (pingPongIndex >= NUM_LEDS - 1) {
            pingPongIndex = NUM_LEDS - 1;
            pingPongDirection = -1;
        } else if (pingPongIndex <= 0) {
            pingPongIndex = 0;
            pingPongDirection = 1;
        }
        
        // Light up current LED
        leds[pingPongIndex] = color;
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
    pingPongIndex = 0;
    pingPongDirection = 1;
    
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
            
        case EFFECT_PING_PONG:
            pingPongEffect(CRGB::Red, 20);
            break;
    }
}
