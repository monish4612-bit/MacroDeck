# MacroDeck C++ Firmware (Pico W — USB HID + Bluetooth HID + Wi-Fi)

High-speed C++ firmware for the **Raspberry Pi Pico W** using the **Earle Philhower RP2040 Arduino core**.

## Features
- **2 kHz debounced matrix scanner** (5 ms per-key debounce, zero Python overhead)
- **Interrupt-driven EC11 rotary encoder** (`GP0`/`GP1`, `C` → `GND`)
- **USB HID** wired keyboard + media keys (`ENABLE_USB_HID = 1`)
- **Bluetooth Low Energy (BLE) HID** keyboard (`ENABLE_BLE = 1`, advertises as `MacroDeck`)
- **Wi-Fi Web Dashboard** (`ENABLE_WIFI = 1`, creates hotspot `MacroDeck-AP` / password `macrodeck123` at `http://192.168.42.1`) to switch between USB/BLE mode and trigger macros wirelessly

## Pin Mapping (from `pcb/manufacturing/hackpad_trading.net`)
| Signal | Pico W GPIO | Notes |
| :--- | :--- | :--- |
| `ROW0`–`ROW3` | `GP2`, `GP3`, `GP4`, `GP5` | Driven HIGH (`OUTPUT`) — connected to `1N4148` diode anodes |
| `COL0`–`COL2` | `GP6`, `GP7`, `GP8` | Read with `INPUT_PULLDOWN` — connected to switch pins |
| `ENC_A`, `ENC_B` | `GP0`, `GP1` | `INPUT_PULLUP` with `CHANGE` interrupts (`C` → `GND`) |
| `ENC_SW` | Matrix `(ROW0, COL0)` | Push switch via `D12` |

## How to Flash (Arduino IDE)
1. Install **Arduino IDE 2.x** and add the Earle Philhower board URL in *Preferences → Additional Boards Manager URLs*:
   `https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json`
2. In *Boards Manager*, install **Raspberry Pi Pico/RP2040** by Earle F. Philhower.
3. Open `firmware_cpp/MacroDeck.ino`.
4. Set:
   - **Board:** `Raspberry Pi Pico W`
   - **IP/Bluetooth Stack:** `IPv4 + Bluetooth`
5. Customize `WIFI_SSID`, `WIFI_PASSWORD`, and `KEYMAP` in `config.h` / `MacroDeck.ino`.
6. Hold **BOOTSEL** on the Pico W, plug in USB, and click **Upload**.

*(Prefer CircuitPython? The original KMK version is still available in `firmware/`.)*
