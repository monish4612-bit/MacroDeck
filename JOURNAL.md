# December 23, 2026: KiCad Schematic & PCB Layout

Created the schematic and 2-layer PCB layout for MacroDeck (`100×100 mm`) using a Raspberry Pi Pico W, 11 MX-compatible mechanical switches, 1 EC11 5-pin rotary encoder with push switch, and 12 `1N4148` DO-35 through-hole diodes in a 4×3 matrix (`ROW2COL`). Added 4 corner mounting holes, routed the board, exported the netlist and `pcb/manufacturing/GERBER.zip`, and verified the Gerbers on LionCircuits.

![MacroDeck 3D Enclosure Views](3d_enclosure/hackpad_full_assembly_views.png)

# December 23, 2026: Parametric 3D Enclosure & Printable Parts

Designed a 2-piece parametric split enclosure in Build123d (`105.6×105.6 mm`, 2.4 mm walls, 4 mm standoffs, alignment lip, USB cutout, Pico window, and debossed top/bottom emblem), along with a matching 6 mm D-shaft EC11 knob and optional 1u MX keycap. Exported the native Fusion 360 source file (`3d_enclosure/hackpad_full_assembly.f3d`), full assembly STEP, and split printable `.step` and `.stl` files (`top_case`, `bottom_case`, `ec11_knob`, `mx_keycap_1u`) inside `3d_enclosure/parts/`.

![MacroDeck 3D Enclosure Views](3d_enclosure/hackpad_full_assembly_views.png)

# December 23, 2026: C++ TradingView Firmware (USB, BLE & Wi-Fi)

Wrote high-speed C++ firmware (`firmware_cpp/MacroDeck/MacroDeck.ino` and `config.h`) for the Raspberry Pi Pico W matched directly to `pcb/manufacturing/hackpad_trading.net`: 2 kHz debounced `ROW2COL` matrix scanner (`ROW0–3` on `GP2–GP5`, `COL0–2` on `GP6–GP8`) and interrupt-driven EC11 encoder (`GP0`/`GP1`, `C` to `GND`, push switch at `(ROW0, COL0)` via `D12`). Added USB HID + BLE HID keyboard modes, a built-in Wi-Fi web panel to switch modes and trigger macros wirelessly, and a TradingView keymap (`Buy`, `Sell`, `Trendline`, `H-Line`, `V-Line`, `1m`/`5m`/`15m` timeframes, `Undo`, `Alert`, `Save`, `Reset View`, and encoder chart zoom).

![MacroDeck 3D Enclosure Views](3d_enclosure/hackpad_full_assembly_views.png)

# December 23, 2026: BOM, Sourcing & Cost Optimization

Verified component footprints against the KiCad netlist and sourced all parts with links: Raspberry Pi Pico W with pre-soldered headers & USB cable (swapped from Pico 2 W to save ₹450), Red linear MX switches, CentIoT EC11 5-pin D-shaft encoder, `1N4148` DO-35 diodes, and 3 sets of 5 Blank DSA 1u keycaps from Meckeys. Optimized the LionCircuits PCB quote from ₹5,001 (Black) down to ₹1,877 (Green) and lowered the Blaster 3D quote from ₹619 (fused assembly, 100% infill) to ₹387 (3 split parts, 20% infill PLA+). Exported `BOM.md` and `BOM.csv` (`Total: 4319.00 INR`).

![MacroDeck 3D Enclosure Views](3d_enclosure/hackpad_full_assembly_views.png)
