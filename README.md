# Morphing ClockQ

A WiFi-connected RGB LED matrix clock for the ESP8266, with morphing digit
animations, live weather, a modern web-based config UI, and optional MQTT /
Home Assistant integration. This is a remix of Hari's original Morphing
Clock, carried forward through several community versions (see
[Credits](#credits)).

![Morphing ClockQ](src/morphclock.png)

## Features

- **Morphing digit animation** clock display on a 64x32 PxMatrix-compatible
  RGB LED panel, with configurable color palettes and day/night brightness
  dimming.
- **Live weather** - temperature, humidity, wind, and animated condition
  icons, with a choice of five weather services (WeatherAPI.com,
  WeatherBit.io, PirateWeather, Open-Meteo, WeatherUnlocked). Open-Meteo
  needs no account or API key and is the recommended default.
- **Web-based configuration** at the device's IP address - WiFi, clock
  format, display, night dimming, and weather settings, plus a live status
  dashboard (WiFi signal, free memory, uptime, last weather update).
- **MQTT / Home Assistant integration** (optional) - publishes temperature,
  humidity, WiFi signal, free memory, and uptime to an MQTT broker, with
  Home Assistant MQTT Discovery so the device shows up automatically.
- **MQTT temperature feeds screen** - subscribe to up to 4 external MQTT
  topics (e.g. other room sensors) and the display periodically rotates to
  a 2x2 grid showing them, configured on its own `/temps` page.
- **OTA updates** over WiFi once the device is on your network, in addition
  to the initial USB flash.

## Hardware

- An ESP8266 board (developed against a NodeMCU 1.0 / ESP-12E module).
- A PxMatrix-compatible 64x32 RGB LED matrix panel.
- Wiring and full hardware build instructions: https://youtu.be/5IvTE6gUA08

## Building / Flashing

This project builds with [PlatformIO](https://platformio.org/) (VSCode
extension or CLI) - see [platformio.ini](platformio.ini). The Arduino IDE is
not supported by this fork's build setup.

The ESP8266 platform is intentionally pinned to `espressif8266@2.6.3`
(Arduino core 2.7.4). Newer core versions will not compile this sketch -
see the comments in `platformio.ini` for why.

1. **Clone this repo** and open it in VSCode with the PlatformIO extension
   (or use the `pio` CLI directly).
2. **Set up your local config**: copy `src/paramsEDITMEFIRST.h` to
   `src/params.h` and fill in your WiFi SSID/password and weather location
   (postal code or latitude/longitude, depending on the weather service).
   `src/params.h` is gitignored on purpose - it's where your real
   credentials live locally and it will never be committed.
3. **Build and upload over USB**:
   ```
   pio run -e nodemcuv2 -t upload
   ```
   (Or use the PlatformIO sidebar's Upload button, with the `nodemcuv2`
   environment selected.)
4. **Wireless (OTA) updates**, once the device is already on your network:
   ```
   pio run -e nodemcuv2_ota -t upload
   ```
   This targets the device's mDNS hostname (`morphclockq2.local`).

### First boot

The device's config is stored in LittleFS on the ESP8266 itself, separate
from `params.h`. On first boot (or after a flash-layout change), it falls
back to the values in `params.h` and creates its own config file from
them. After that, changes made through the web UI persist on the device
independently of `params.h`.

## Web interface

Once connected to WiFi, the device serves two pages at its IP address
(shown briefly on the display at boot, or check your router's DHCP client
list / try `http://morphclockq2.local/`):

- **`/`** - main settings (WiFi, clock/date format, display brightness and
  color, night dimming hours, weather service and location) plus a live
  status dashboard.
- **`/temps`** - configure up to 4 MQTT-fed temperature feeds shown on the
  matrix's rotating temps screen.

## MQTT / Home Assistant

Leave `mqtt_broker` blank in `params.h` to disable MQTT entirely (the
default). To enable it, set `mqtt_broker`, `mqtt_port`, `mqtt_user`, and
`mqtt_pass` to your broker's details. The device will:

- Publish temperature, humidity, WiFi signal strength, free memory, and
  uptime under `<mqtt_prefix>/...`.
- Publish Home Assistant MQTT Discovery messages so a "Morphing ClockQ"
  device with those sensors appears automatically - no manual YAML needed.
- Publish an `online`/`offline` availability topic (MQTT LWT), so Home
  Assistant correctly shows the device as unavailable if it drops off the
  network.

For the temperature feeds screen, each feed subscribes to an MQTT topic
that's expected to publish a plain numeric value (the usual convention for
Home Assistant and most MQTT temperature sensors) - configure these on the
`/temps` page, no reflash required.

## Notes

- Daylight Saving Time defaults to the EU rule in the vendored NTP client
  library; this fork patches it to `DST_ZONE_USA` (see
  `lib/NtpClientLib/src/NtpClientLib.h`).
- The onboard font used for small text (weather details, temperature feed
  labels) doesn't include a real degree symbol, so temperatures are shown
  as e.g. `72F` rather than `72°F`.
- Software-only (no hardware changes) setup walkthrough:
  https://youtu.be/_MmN9ZMG3VI
- Full weather-service setup details: [src/weather.pdf](src/weather.pdf)

## Credits

This version of Hari's Morphing Clock builds on several remix versions,
including timz3818's. Thanks to everyone who's contributed enhancements
along the way.

## License

The changes and additions in this repository are MIT licensed. Hari Wiguna's original Morphing Clock code, and code from earlier remixes, was published without a license and remains its authors'. See [LICENSE](LICENSE) for details.
