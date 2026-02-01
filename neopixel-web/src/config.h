#ifndef CONFIG_H
#define CONFIG_H

// ============================================
// WiFi Configuration
// ============================================
// WiFi credentials are loaded from .env file via build flags
// Fallback values used if .env is missing
#ifndef WIFI_SSID
#define WIFI_SSID     "DefaultSSID"
#endif

#ifndef WIFI_PASSWORD
#define WIFI_PASSWORD "DefaultPassword"
#endif

// Static IP Configuration (optional - improves connection stability)
// Uncomment the line below to enable static IP
// #define USE_STATIC_IP

#ifdef USE_STATIC_IP
#define STATIC_IP_ADDR  10, 160, 1, 200    // Static IP for ESP32
#define GATEWAY_ADDR    10, 160, 1, 1      // Router gateway
#define SUBNET_MASK     255, 255, 255, 0   // Subnet mask
#define DNS_ADDR        8, 8, 8, 8         // DNS server (Google DNS)
#endif

// ============================================
// NeoPixel Configuration
// ============================================
#define NEOPIXEL_PIN    4       // GPIO 4 - Data pin for NeoPixel strip
#define NUM_LEDS        300     // Number of LEDs in the strip
#define BRIGHTNESS      128     // Default brightness (0-255)

// ============================================
// Button Configuration
// ============================================
#define BUTTON_PIN      5       // GPIO 5 - Physical button pin
#define DEBOUNCE_MS     50      // Debounce time in milliseconds

// ============================================
// Web Server Configuration
// ============================================
#define WEB_SERVER_PORT 80

#endif // CONFIG_H
