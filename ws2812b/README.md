# ESP32 WS2812B LED Controller

A PlatformIO-based LED strip controller for ESP32 with WS2812B addressable LEDs.

## Features

- **Multiple LED Effects** — Rainbow, breathing, color wipe, solid colors
- **Serial Control** — Interactive commands via serial monitor
- **System Diagnostics** — Displays chip info, WiFi scan on startup
- **Non-blocking Effects** — Smooth animations without delays

## Hardware Requirements

- ESP32 development board
- WS2812B LED strip (default: 5 LEDs)
- 5V power supply (for LED strip)
- Data wire connected to GPIO 4

## Wiring

| WS2812B | ESP32 | Power Supply |
|---------|-------|--------------|
| VCC     | -     | 5V           |
| GND     | GND   | GND          |
| DIN     | GPIO4 | -            |

**Note:** Connect all GNDs together. For longer strips (>10 LEDs), use an external 5V power supply for the LEDs.

## Configuration

Edit `src/ws2812b.h` to adjust:

```cpp
#define WS2812B_PIN     4       // GPIO pin for data
#define NUM_LEDS        5       // Number of LEDs in strip
#define BRIGHTNESS      128     // Default brightness (0-255)
```

## Serial Commands

| Key | Effect |
|-----|--------|
| `r` | Rainbow effect |
| `b` | Breathing effect (blue) |
| `w` | Color wipe (green) |
| `0` | Turn off |
| `1` | Solid red |
| `2` | Solid green |
| `3` | Solid blue |
| `d` | Run demo |
| `?` | Show help |

## Commands

### Build

```bash
pio run
```

### Upload to ESP32

```bash
pio run --target upload
```

### Monitor Serial Output

```bash
pio device monitor
```

### Build, Upload, and Monitor

```bash
pio run --target upload --target monitor
```

## Project Structure

```bash
ws2812b/
├── platformio.ini       # PlatformIO configuration
├── README.md            # This file
└── src/
    ├── main.cpp         # Main controller logic
    ├── ws2812b.cpp      # LED strip functions
    ├── ws2812b.h        # LED configuration & declarations
    ├── system_info.cpp  # System info display
    ├── system_info.h
    ├── wifi_scan.cpp    # WiFi scanner
    ├── wifi_scan.h
    ├── utils.cpp        # Utility functions
    └── utils.h
```

## Dependencies

- [FastLED](https://github.com/FastLED/FastLED) — Automatically installed by PlatformIO

## License

This project is provided as-is for educational purposes.
