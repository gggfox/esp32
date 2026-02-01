use esp_idf_svc::hal::gpio::*;
use esp_idf_svc::hal::peripherals::Peripherals;
use std::thread;
use std::time::Duration;

fn main() -> anyhow::Result<()> {
    // It is necessary to call this function once. Otherwise some patches to the runtime
    // implemented by esp-idf-sys might not link properly. See https://github.com/esp-rs/esp-idf-template/issues/71
    esp_idf_svc::sys::link_patches();

    // Bind the log crate to the ESP Logging facilities
    esp_idf_svc::log::EspLogger::initialize_default();

    log::info!("External LED Test - GPIO 4");
    log::info!("Blinking every 1 second...");

    let peripherals = Peripherals::take()?;
    let mut led = PinDriver::output(peripherals.pins.gpio4)?;

    loop {
        led.set_high()?;
        log::info!("LED ON");
        thread::sleep(Duration::from_secs(1));

        led.set_low()?;
        log::info!("LED OFF");
        thread::sleep(Duration::from_secs(1));
    }
}
