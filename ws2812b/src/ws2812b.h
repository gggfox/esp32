#ifndef WS2812B_H
#define WS2812B_H

#include <FastLED.h>

// WS2812B Configuration
#define WS2812B_PIN     4       // GPIO 4 - safe boot pin
#define NUM_LEDS        300     // Full LED strip
#define BRIGHTNESS      128     // Default brightness (0-255)

// Effect types
enum LedEffect {
    EFFECT_OFF,
    EFFECT_SOLID_RED,
    EFFECT_SOLID_GREEN,
    EFFECT_SOLID_BLUE,
    EFFECT_RAINBOW,
    EFFECT_BREATHING,
    EFFECT_COLOR_WIPE,
    EFFECT_PING_PONG
};

// Function declarations
void initLedStrip();
void setAllColor(uint8_t r, uint8_t g, uint8_t b);
void setAllColor(CRGB color);
void clearStrip();
void rainbowEffect();
void colorWipe(CRGB color, int wait = 10);
void breathingEffect(CRGB color);
void pingPongEffect(CRGB color, int speed = 20);
void runLedStripDemo();
void updateLedEffect(LedEffect effect);
void setCurrentEffect(LedEffect effect);

#endif // WS2812B_H
