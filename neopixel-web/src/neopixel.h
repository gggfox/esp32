#ifndef NEOPIXEL_H
#define NEOPIXEL_H

#include <Adafruit_NeoPixel.h>
#include "config.h"

// Effect types
enum LedEffect {
    EFFECT_RAINBOW,       // Default effect
    EFFECT_BREATHING,
    EFFECT_COLOR_WIPE,
    EFFECT_PING_PONG,
    EFFECT_SOLID_RED,
    EFFECT_SOLID_GREEN,
    EFFECT_SOLID_BLUE,
    EFFECT_OFF,
    EFFECT_COUNT          // Total number of effects (for cycling)
};

// Effect names for web interface
extern const char* effectNames[];

// Function declarations
void initNeoPixel();
void setAllColor(uint8_t r, uint8_t g, uint8_t b);
void setAllColor(uint32_t color);
void clearStrip();
void setBrightness(uint8_t brightness);

// Effect functions (non-blocking)
void rainbowEffect();
void breathingEffect();
void colorWipeEffect();
void pingPongEffect();

// Effect management
void setCurrentEffect(LedEffect effect);
LedEffect getCurrentEffect();
void updateLedEffect();
void nextEffect();
const char* getEffectName(LedEffect effect);
LedEffect getEffectByName(const char* name);

#endif // NEOPIXEL_H
