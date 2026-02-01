# External LED Test - Rust

A simple ESP32 project written in Rust that blinks an external LED connected to GPIO 4.

This is the Rust equivalent of the `external-led-test` PlatformIO/Arduino project.

## Hardware Setup

- ESP32 development board
- External LED connected to GPIO 4 (with appropriate resistor)

## Prerequisites

### 1. Install Rust (if not already installed)

```bash
curl --proto '=https' --tlsv1.2 -sSf https://sh.rustup.rs | sh
```

### 2. Install ESP32 Rust toolchain

Install `espup`, which sets up the complete ESP32 Rust development environment:

```bash
cargo install espup
espup install
```

After installation, source the environment (add to your shell profile for persistence):

```bash
. $HOME/export-esp.sh
```

### 3. Install flashing tools

```bash
cargo install cargo-espflash espflash
```

### 4. Install ldproxy (linker proxy)

```bash
cargo install ldproxy
```

## Building

```bash
cargo build --release
```

The first build will take several minutes as it downloads and compiles the ESP-IDF framework.

## Flashing

Flash the firmware and open the serial monitor:

```bash
cargo espflash flash --release --port /dev/cu.usbserial-0001 --monitor
```

Or use cargo run (configured in `.cargo/config.toml`):

```bash
cargo run --release
```

## Serial Monitor Only

To just monitor serial output without flashing:

```bash
espflash monitor --port /dev/cu.usbserial-0001
```

## Expected Output

```
I (XXX) external_led_test_rust: External LED Test - GPIO 4
I (XXX) external_led_test_rust: Blinking every 1 second...
I (XXX) external_led_test_rust: LED ON
I (XXX) external_led_test_rust: LED OFF
I (XXX) external_led_test_rust: LED ON
...
```

## Troubleshooting

### "esp" toolchain not found

Make sure you've sourced the ESP environment:

```bash
. $HOME/export-esp.sh
```

### Permission denied on serial port

On macOS, you may need to grant terminal access to the USB device. On Linux, add your user to the `dialout` group:

```bash
sudo usermod -a -G dialout $USER
```

### Build fails with linker errors

Ensure `ldproxy` is installed and the ESP environment is sourced:

```bash
cargo install ldproxy
. $HOME/export-esp.sh
```

## Project Structure

```
external-led-test-rust/
├── .cargo/
│   └── config.toml       # Build target and linker configuration
├── src/
│   └── main.rs           # Main application code
├── Cargo.toml            # Dependencies and project metadata
├── build.rs              # Build script for ESP-IDF integration
├── rust-toolchain.toml   # Rust toolchain specification (esp channel)
├── sdkconfig.defaults    # ESP-IDF SDK configuration defaults
└── README.md             # This file
```

## License

MIT
