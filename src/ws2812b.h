#ifndef WS2812B_H
#define WS2812B_H

#include <FastLED.h>

// WS2812B Configuration
#define WS2812B_PIN     4       // GPIO 4 - safe boot pin
#define NUM_LEDS        5     // Number of LEDs in the strip
#define LED_TYPE        WS2812B
#define COLOR_ORDER     GRB
#define BRIGHTNESS      128     // Default brightness (0-255)

// Effect types
enum LedEffect {
    EFFECT_OFF,
    EFFECT_SOLID_RED,
    EFFECT_SOLID_GREEN,
    EFFECT_SOLID_BLUE,
    EFFECT_RAINBOW,
    EFFECT_BREATHING,
    EFFECT_COLOR_WIPE
};

// Function declarations
void initLedStrip();
void setAllColor(CRGB color);
void clearStrip();
void rainbowEffect();
void colorWipe(CRGB color, int wait = 10);
void breathingEffect(CRGB color);
void runLedStripDemo();
void updateLedEffect(LedEffect effect);
void setCurrentEffect(LedEffect effect);

#endif // WS2812B_H
