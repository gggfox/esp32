# ESP32 Diagnostic Test

A PlatformIO-based diagnostic tool for ESP32 development boards. This project runs a series of hardware tests to verify your ESP32 is functioning correctly.

## Features

- **System Information** — Displays chip model, revision, CPU cores, frequency, flash size, free heap, SDK version, and MAC address
- **LED Test** — Blinks the built-in LED on GPIO 2 to verify basic I/O functionality
- **WiFi Scanner** — Scans for nearby WiFi networks to verify radio hardware
- **Serial Echo** — Echoes back any characters sent via serial monitor

## Requirements

- **PlatformIO** — Either:
  - [PlatformIO IDE](https://platformio.org/platformio-ide) (VS Code extension) — recommended
  - [PlatformIO Core](https://platformio.org/install/cli) (CLI)
- **Hardware**:
  - ESP32 development board (ESP32-DevKitC, NodeMCU-32S, or similar)
  - USB cable (must be data-capable, not charge-only)
- **Drivers** (if needed):
  - CP210x drivers for boards with Silicon Labs USB-to-UART
  - CH340 drivers for boards with CH340 USB-to-UART

## Installation

### Option 1: PlatformIO IDE (VS Code)

1. Install [Visual Studio Code](https://code.visualstudio.com/)
2. Install the PlatformIO IDE extension from the VS Code marketplace
3. Clone or download this project
4. Open the project folder in VS Code
5. PlatformIO will automatically install dependencies

### Option 2: PlatformIO Core (CLI)

```bash
# Install PlatformIO Core
pip install platformio

# Navigate to project directory
cd esp32

# Install dependencies (automatic on first build)
pio pkg install
```

## Configuration

Before uploading, you may need to update the serial port in `platformio.ini`:

```ini
upload_port = /dev/cu.usbserial-0001
monitor_port = /dev/cu.usbserial-0001
```

### Finding Your Serial Port

**macOS:**

```bash
ls /dev/cu.*
# Look for: /dev/cu.usbserial-XXXX or /dev/cu.SLAB_USBtoUART
```

**Linux:**

```bash
ls /dev/ttyUSB* /dev/ttyACM*
# Usually: /dev/ttyUSB0 or /dev/ttyACM0
```

**Windows:**

- Open Device Manager → Ports (COM & LPT)
- Look for: COM3, COM4, etc.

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

Press `Ctrl+C` to exit the monitor.

### Build, Upload, and Monitor (All-in-One)

```bash
pio run --target upload --target monitor
```

### Clean Build Files

```bash
pio run --target clean
```

## Expected Output

When running successfully, you should see output similar to:

```bash
========================================
     ESP32 DIAGNOSTIC TEST
========================================

[SYSTEM INFO]
Chip Model: ESP32-D0WDQ6
Chip Revision: 1
CPU Cores: 2
CPU Frequency: 240 MHz
Flash Size: 4 MB
Free Heap: 298756 bytes
SDK Version: v4.4.2
MAC Address: AA:BB:CC:DD:EE:FF

[LED TEST]
Blinking LED on GPIO 2...
LED: ON -> OFF -> LED: ON -> OFF -> LED: ON -> OFF
LED test complete (visual confirmation required)

[WIFI SCAN]
Setting WiFi to station mode...
Scanning for networks...
Found 5 network(s):

  1. MyNetwork               -45 dBm  [Excellent]  [WPA2]
  2. Neighbor_WiFi           -62 dBm  [Good]       [WPA2]
  ...

WiFi scan complete - radio hardware verified!

========================================
All tests completed!
LED will continue blinking. Serial echo active.
========================================

Type anything to test serial echo...
```

## Troubleshooting

### Serial Port Not Found

- Ensure the USB cable supports data transfer (not charge-only)
- Try a different USB port
- Install the appropriate USB-to-UART drivers for your board
- On Linux, you may need to add your user to the `dialout` group:

  ```bash
  sudo usermod -a -G dialout $USER
  # Log out and back in for changes to take effect
  ```

### Upload Fails / Times Out

Some ESP32 boards require you to hold the **BOOT** button during upload:

1. Start the upload command
2. When you see "Connecting...", hold the BOOT button
3. Release after upload begins

### Permission Denied (Linux)

```bash
sudo chmod 666 /dev/ttyUSB0
# Or add yourself to dialout group (permanent fix - see above)
```

### No LED Blinking

- Verify your board has an LED on GPIO 2 (most do, but not all)
- Some boards use a different GPIO for the built-in LED — check your board's pinout

### WiFi Scan Shows No Networks

- Ensure you're not in an RF-shielded environment
- The ESP32's antenna may have issues — try a different board

## Project Structure

```bash
esp-test/
├── platformio.ini       # PlatformIO configuration
├── README.md            # This file
└── src/
    ├── main.cpp         # Main diagnostic runner
    ├── system_info.cpp  # System info display
    ├── system_info.h
    ├── wifi_scan.cpp    # WiFi scanner
    ├── wifi_scan.h
    ├── led_test.cpp     # Built-in LED test
    ├── led_test.h
    ├── utils.cpp        # Utility functions
    └── utils.h
```

## Dependencies

PlatformIO automatically downloads and manages the following packages on first build (stored in `~/.platformio/`):

### ESP32 Platform & Tools

| Package | Description |
|---------|-------------|
| `espressif32` | ESP32 platform definition |
| `toolchain-xtensa-esp32` | GCC cross-compiler for ESP32 (~500MB) |
| `framework-arduinoespressif32` | Arduino framework with WiFi, BT libraries |
| `tool-esptoolpy` | Firmware flashing utility |
| `tool-scons` | Build system |
| `tool-mkspiffs` | SPIFFS filesystem image tool |
| `tool-mklittlefs` | LittleFS filesystem image tool |
| `tool-mkfatfs` | FAT filesystem image tool |

### Python Dependencies (for esptool)

```bash
cryptography, ecdsa, bitstring, reedsolo, intelhex, bitarray, cffi, pycparser, six
```

**Note:** First build requires ~1.5GB of free disk space for downloading and extracting these tools. After installation, they use approximately 1GB.

## License

This project is provided as-is for educational and diagnostic purposes.
