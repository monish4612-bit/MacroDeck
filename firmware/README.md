# MacroDeck Firmware (CircuitPython + KMK)

Ready-to-flash **KMK** firmware for the **Raspberry Pi Pico / Pico W**, wired to match `pcb/manufacturing/hackpad_trading.net`.

## Pin Mapping (from Netlist)
| Signal | Pico GPIO | Notes |
| :--- | :--- | :--- |
| `ROW0`–`ROW3` | `GP2`, `GP3`, `GP4`, `GP5` | Connected to `1N4148` diode anodes |
| `COL0`–`COL2` | `GP6`, `GP7`, `GP8` | Connected to switch pins |
| `ENC_A`, `ENC_B` | `GP0`, `GP1` | EC11 rotary encoder (`C` → `GND`) |
| `ENC_SW` | Matrix `(ROW0, COL0)` | Push switch via `D12` |

- **Diode orientation:** `ROW2COL` (`anode → ROW`, `cathode → switch → COL`)

## Setup Instructions
1. Hold **BOOTSEL** on the Raspberry Pi Pico W while plugging it into USB.
2. Flash the latest **CircuitPython** `.uf2` for **Raspberry Pi Pico W** onto the `RPI-RP2` drive.
3. Download the **KMK** firmware repository and copy the `kmk/` folder to `CIRCUITPY/lib/kmk/`.
4. Copy `firmware/main.py` from this repo to `CIRCUITPY/code.py`.
5. Edit `keyboard.keymap` and `encoder_handler.map` in `code.py` to customize your shortcuts.
