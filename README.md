# Arduino

Various Arduino projects, centered around a soil-moisture sensor built on the
**Arduino Nano ESP32** that reports readings over UART to a **Heltec T114**
(for relay over Meshtastic), with iterations adding an RGB status LED.

## Sketches

- **`grok_sketch/grok_sketch.ino`** — Baseline soil moisture sensor. Reads an
  analog soil sensor on `A0`, averages 10 samples, maps the raw reading to a
  0–100% moisture value, and sends it as JSON (`{"soil":<pct>,"raw":<raw>}`)
  over UART1 (pins RX=2, TX=3, 115200 baud) to a Heltec T114 every 10 seconds.
  Also prints the message to the USB serial monitor for debugging.

- **`grok_sketch_withLedWorking/grok_sketch_withLedWorking.ino`** — Adds an
  RGB LED (pins `A4`/`A5`/`A6`) that changes color based on moisture level
  (red = dry, blue = medium, green = wet), plus a sensor power pin
  (`SOIL_POWER_PIN`, pin 7) that is switched on only while taking a reading,
  to reduce corrosion/power draw on the probe. Sends to the T114 at 115200
  baud every 3 seconds.

- **`grok_sketch_noLedWorking/grok_sketch_noLedWorking.ino`** — An earlier
  variant with the RGB LED on pins 4/5/6, different moisture calibration
  values (tuned for a capacitive sensor where a higher raw value means
  drier), and UART to the T114 at 9600 baud every 10 seconds.

- **`sketch_apr3b/sketch_apr3b.ino`** — Placeholder/tester file (body
  commented out).

- **`sketch_apr3b/SoilSensor1.ino`** — Another early soil sensor variant,
  using UART1 on pins RX=9/TX=10 at 57600 baud, with commented-out scaffolding
  for an RTC (DS3231) module that was not wired in.

## Libraries

- **`libraries/Adafruit_BusIO`** — Vendored copy of Adafruit's BusIO library
  (I2C/SPI device and register abstraction), used as a dependency by other
  Adafruit sensor libraries.

## Hardware notes

- Soil moisture is read on analog pin `A0` and averaged over 10 samples with
  a short delay between each to reduce noise.
- Moisture calibration (`dryValue`/`wetValue` raw ADC readings) differs
  between sketches and must be re-tuned per physical sensor/probe — test in
  dry air and in water/wet soil to find your own values.
- Readings are sent as compact JSON over a UART connection to a Heltec T114
  running Meshtastic, terminated with a newline (required for Meshtastic's
  simple serial mode).
