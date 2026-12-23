# MacroDeck

A custom programmable macropad designed with a **KiCad PCB** and a **parametric Build123d 3D-printed enclosure**.

## Specifications
- **Form factor:** 100 × 100 mm PCB inside a 105.6 × 105.6 mm split enclosure
- **Inputs:** 11 MX-compatible mechanical switches + 1 EC11 rotary encoder
- **Controller:** Raspberry Pi Pico
- **Enclosure:** Parametric 2-piece 3D-printed case with 2.4 mm walls, 4 mm standoffs, alignment lip, 4 corner mounting holes, USB cutout, and Pico window

## Preview
![MacroDeck 3D Enclosure Views](3d_enclosure/hackpad_full_assembly_views.png)

## Repository Structure
- `pcb/` — KiCad schematic (`.kicad_sch`), PCB layout (`.kicad_pcb`), project files, and netlist (`manufacturing/hackpad_trading.net`)
- `3d_enclosure/` — Parametric Build123d script (`.py`), full assembly STEP (`.step`), STL (`.stl`), and multi-view render (`.png`)
