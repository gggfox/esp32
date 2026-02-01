#include <Arduino.h>
#include "neopixel.h"

// NeoPixel strip object
Adafruit_NeoPixel strip(NUM_LEDS, NEOPIXEL_PIN, NEO_GRB + NEO_KHZ800);

// Effect names array
const char* effectNames[] = {
    "rainbow",
    "breathing",
    "colorwipe",
    "pingpong",
    "red",
    "green",
    "blue",
    "off"
};

// Current effect state
static LedEffect currentEffect = EFFECT_RAINBOW;  // Rainbow is default

// Effect state variables
static uint16_t effectHue = 0;
static uint8_t breathBrightness = 0;
static int8_t breathDirection = 1;
static int wipeIndex = 0;
static int pingPongIndex = 0;
static int8_t pingPongDirection = 1;

// Timing variables
static unsigned long lastRainbowUpdate = 0;
static unsigned long lastBreathUpdate = 0;
static unsigned long lastWipeUpdate = 0;
static unsigned long lastPingPongUpdate = 0;

// Helper: Convert HSV to RGB color (NeoPixel uses 16-bit hue)
uint32_t hsvColor(uint16_t hue, uint8_t sat, uint8_t val) {
    return strip.ColorHSV(hue, sat, val);
}

void initNeoPixel() {
    Serial.println("[NeoPixel] Initializing LED strip...");
    Serial.print("  Pin: GPIO ");
    Serial.println(NEOPIXEL_PIN);
    Serial.print("  LEDs: ");
    Serial.println(NUM_LEDS);
    Serial.print("  Brightness: ");
    Serial.println(BRIGHTNESS);
    
    strip.begin();
    strip.setBrightness(BRIGHTNESS);
    strip.show();  // Initialize all pixels to 'off'
    
    Serial.println("[NeoPixel] LED strip initialized!");
    Serial.println();
}

void setAllColor(uint8_t r, uint8_t g, uint8_t b) {
    setAllColor(strip.Color(r, g, b));
}

void setAllColor(uint32_t color) {
    strip.fill(color, 0, NUM_LEDS);
    strip.show();
}

void clearStrip() {
    strip.clear();
    strip.show();
}

void setBrightness(uint8_t brightness) {
    strip.setBrightness(brightness);
    strip.show();
}

// Rainbow effect - cycles through colors
void rainbowEffect() {
    unsigned long now = millis();
    
    if (now - lastRainbowUpdate >= 20) {  // Update every 20ms
        lastRainbowUpdate = now;
        
        // Fill strip with rainbow colors
        for (int i = 0; i < NUM_LEDS; i++) {
            // Spread the hue across the strip
            uint16_t pixelHue = effectHue + (i * 65536L / NUM_LEDS);
            strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(pixelHue)));
        }
        strip.show();
        
        effectHue += 256;  // Shift the rainbow
    }
}

// Breathing effect - pulsing blue
void breathingEffect() {
    unsigned long now = millis();
    
    if (now - lastBreathUpdate >= 10) {  // Update every 10ms
        lastBreathUpdate = now;
        
        // Update brightness
        breathBrightness += breathDirection * 2;
        
        // Reverse at limits
        if (breathBrightness >= 250) {
            breathDirection = -1;
        } else if (breathBrightness <= 5) {
            breathDirection = 1;
        }
        
        // Blue color with variable brightness
        uint8_t scaledBlue = (uint8_t)((breathBrightness * 255UL) / 255);
        uint32_t color = strip.Color(0, 0, scaledBlue);
        strip.fill(color, 0, NUM_LEDS);
        strip.show();
    }
}

// Color wipe effect - fills strip with green one LED at a time
void colorWipeEffect() {
    unsigned long now = millis();
    
    if (now - lastWipeUpdate >= 10) {  // Update every 10ms
        lastWipeUpdate = now;
        
        if (wipeIndex < NUM_LEDS) {
            strip.setPixelColor(wipeIndex, strip.Color(0, 255, 0));  // Green
            strip.show();
            wipeIndex++;
        } else {
            // Reset for next wipe
            wipeIndex = 0;
            strip.clear();
            strip.show();
        }
    }
}

// Ping pong effect - red LED bouncing back and forth
void pingPongEffect() {
    unsigned long now = millis();
    
    if (now - lastPingPongUpdate >= 20) {  // Update every 20ms
        lastPingPongUpdate = now;
        
        // Clear previous LED
        strip.setPixelColor(pingPongIndex, 0);
        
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
        
        // Light up current LED (red)
        strip.setPixelColor(pingPongIndex, strip.Color(255, 0, 0));
        strip.show();
    }
}

void setCurrentEffect(LedEffect effect) {
    currentEffect = effect;
    
    // Reset effect state variables
    effectHue = 0;
    breathBrightness = 0;
    breathDirection = 1;
    wipeIndex = 0;
    pingPongIndex = 0;
    pingPongDirection = 1;
    
    // Clear strip when switching effects
    if (effect == EFFECT_OFF) {
        clearStrip();
    }
    
    Serial.print("[NeoPixel] Effect changed to: ");
    Serial.println(getEffectName(effect));
}

LedEffect getCurrentEffect() {
    return currentEffect;
}

void updateLedEffect() {
    switch (currentEffect) {
        case EFFECT_RAINBOW:
            rainbowEffect();
            break;
            
        case EFFECT_BREATHING:
            breathingEffect();
            break;
            
        case EFFECT_COLOR_WIPE:
            colorWipeEffect();
            break;
            
        case EFFECT_PING_PONG:
            pingPongEffect();
            break;
            
        case EFFECT_SOLID_RED:
            setAllColor(255, 0, 0);
            break;
            
        case EFFECT_SOLID_GREEN:
            setAllColor(0, 255, 0);
            break;
            
        case EFFECT_SOLID_BLUE:
            setAllColor(0, 0, 255);
            break;
            
        case EFFECT_OFF:
            // Already cleared in setCurrentEffect
            break;
            
        default:
            break;
    }
}

void nextEffect() {
    LedEffect next = (LedEffect)((currentEffect + 1) % EFFECT_COUNT);
    setCurrentEffect(next);
}

const char* getEffectName(LedEffect effect) {
    if (effect < EFFECT_COUNT) {
        return effectNames[effect];
    }
    return "unknown";
}

LedEffect getEffectByName(const char* name) {
    for (int i = 0; i < EFFECT_COUNT; i++) {
        if (strcasecmp(name, effectNames[i]) == 0) {
            return (LedEffect)i;
        }
    }
    return EFFECT_OFF;  // Default to off if not found
}
