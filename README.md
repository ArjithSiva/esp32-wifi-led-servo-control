# 08 — ESP32 Wi-Fi LED + Servo Web Control

The ESP32 hosts its own web page with buttons to toggle an LED and move a servo — control
it from your phone/laptop browser over your home Wi-Fi, no app needed.

## Parts used
- ESP32 Dev Board
- SG90 micro servo
- 5mm LED

## Libraries
- `ESP32Servo` (Library Manager — the plain `Servo` library doesn't support ESP32)
- `WiFi` (built into the ESP32 board package)
- `WebServer` (built into the ESP32 board package)

## Wiring

| LED | ESP32 |
|---|---|
| Anode | GPIO2 (through resistor if available) |
| Cathode | GND |

| SG90 servo | ESP32 |
|---|---|
| Signal | GPIO4 |
| VCC | **5V/VIN pin** (servo needs 5V; ESP32 3V3 pin can't supply enough current for a servo under load) |
| GND | GND (shared with ESP32 GND) |

## How it works
On boot, the ESP32 connects to your Wi-Fi and prints its IP address to Serial. It then
serves a small HTML page with buttons. Each button click hits a URL like `/led/on` or
`/servo/90`, which the ESP32 handles and responds to.

## Setup
1. Open `esp32_web_control.ino`, set `WIFI_SSID` and `WIFI_PASSWORD` at the top.
2. Select Board: your ESP32 dev board model (e.g. "ESP32 Dev Module"), select the port.
3. Upload, then open Serial Monitor at 115200 baud — note the printed IP address.
4. On your phone (same Wi-Fi network), open a browser and go to `http://<that-ip>/`.
