# MacroDeck

A custom programmable macropad designed with a **KiCad PCB**, a **parametric Build123d 3D-printed enclosure**, and **KMK (CircuitPython) firmware**.

## Specifications
- **Form factor:** 100 × 100 mm 2-layer PCB inside a 105.6 × 105.6 mm 2-piece split enclosure
- **Inputs:** 11 MX-compatible mechanical switches + 1 EC11 rotary encoder (with push switch) in a 4×3 diode matrix (`1N4148`, `ROW2COL`)
- **Controller:** Raspberry Pi Pico / Pico W (RP2040)
- **Enclosure:** 2.4 mm walls, 4 mm standoffs, alignment lip, 4 corner mounting holes, USB cutout, Pico window, and printable EC11 knob
- **Estimated Build Cost:** **₹4,319** (~\$51.40 USD, before PCB GST/shipping) — see [BOM.md](BOM.md)

## Preview
![MacroDeck 3D Enclosure Views](3d_enclosure/hackpad_full_assembly_views.png)

## Repository Structure
- `pcb/` — KiCad schematic (`.kicad_sch`), PCB layout (`.kicad_pcb`), project files, and netlist (`manufacturing/hackpad_trading.net`)
- `GERBER.zip` — Production Gerber and drill files (ready for fabrication)
- `3d_enclosure/` — Parametric Build123d script (`.py`), full assembly (`.step`/`.stl`), and preview image (`.png`)
- `3d_enclosure/parts/` — Individual 3D-printable part files (`bottom_case`, `top_case`, `ec11_knob`, optional `mx_keycap_1u`)
- `firmware/` — Ready-to-flash KMK/CircuitPython firmware (`main.py`) and setup guide (`README.md`)
- `BOM.md` — Bill of materials with quantities, specs, vendors, and prices
