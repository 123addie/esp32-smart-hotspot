# ESP32 Smart Hotspot

A small ESP32 project that creates a password-protected Wi-Fi access point and hosts a local device dashboard.

## Features

- Creates a WPA2-protected Wi-Fi hotspot.
- Uses a configurable SSID and password.
- Hosts a local web dashboard at `http://192.168.4.1`.
- Reports the number of currently connected Wi-Fi stations.
- Provides a JSON endpoint at `/api/devices`.
- Runs locally; an internet connection is **not** provided.

## Hardware

- ESP32 development board (ESP32-WROOM-32 / DevKit V1 recommended)
- USB data cable
- Computer with Arduino IDE

This project targets the original ESP32 family using the Arduino-ESP32 core. Other variants (ESP32-C3/S2/S3) may need board-specific testing.

## Quick start (Arduino IDE)

1. Install [Arduino IDE](https://www.arduino.cc/en/software).
2. In **File → Preferences**, add this Boards Manager URL if it is not already present:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. Open **Tools → Board → Boards Manager**, search for `esp32`, and install **esp32 by Espressif Systems**.
4. Open `src/esp32_smart_hotspot.ino`.
5. Change `WIFI_SSID` and `WIFI_PASSWORD` near the top of the sketch.
6. Connect the ESP32 using a USB data cable.
7. Select the correct ESP32 board and serial port under **Tools**.
8. Click **Upload**. If the upload stalls at connecting, hold the board's **BOOT** button while the IDE begins connecting, then release it.
9. Open Serial Monitor at **115200 baud**.

## Connect a device

1. On your phone, laptop, or supported IoT device, open Wi-Fi settings.
2. Join the SSID configured in the sketch.
3. Enter the configured password.
4. Open `http://192.168.4.1` in a browser.

Default credentials in this example:

- SSID: `ESP32_SMART_NETWORK`
- Password: `SmartDevice123`

**Change the example password before deploying.** Use a password of at least 8 characters.

## HTTP endpoints

| Endpoint | Description |
|---|---|
| `/` | Dashboard |
| `/api/devices` | JSON containing the connected station count and network details |

Example JSON response:

```json
{
  "connected_devices": 2,
  "ssid": "ESP32_SMART_NETWORK",
  "ip": "192.168.4.1"
}
```

The ESP32 access point supports up to 8 stations in this example. Actual capacity and performance depend on the board, power supply, and Wi-Fi environment.

## Configuration

Edit these constants in `src/esp32_smart_hotspot.ino`:

```cpp
const char* WIFI_SSID = "ESP32_SMART_NETWORK";
const char* WIFI_PASSWORD = "ChangeThis123";
constexpr uint8_t MAX_CLIENTS = 8;
```

## Troubleshooting

- **Board not detected:** Try another USB cable (some cables are charge-only), USB port, or driver for your board's USB-UART chip.
- **Upload won't start:** Select the correct board/port. Hold **BOOT** while upload connects if your board requires it.
- **Can't see hotspot:** Confirm the sketch uploaded and check Serial Monitor. Keep the board powered.
- **Can't open dashboard:** Confirm the device is connected to the ESP32 SSID and browse to `http://192.168.4.1` (not HTTPS).
- **Device says “No internet”:** This is expected. The ESP32 is providing a local network only.

## Security and privacy

- Do not use the default password in a real deployment.
- This example has no user login for the dashboard. Anyone connected to the hotspot can view the dashboard.
- Do not expose the dashboard to the public internet.
- The project only reports the number of connected stations; it does not identify, monitor, or inspect their traffic.

## Project structure

```text
esp32-smart-hotspot/
├── .gitignore
├── LICENSE
├── README.md
├── docs/
│   └── wiring.md
└── src/
    └── esp32_smart_hotspot.ino
```

## License

MIT. See [LICENSE](LICENSE).
