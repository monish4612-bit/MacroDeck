from build123d import *

# --- Parametric dimensions derived from hackpad_trading.kicad_pcb ---
pcb_min_x, pcb_max_x = 90.0, 190.0
pcb_min_y, pcb_max_y = -140.0, -40.0
pcb_cx = 0.5 * (pcb_min_x + pcb_max_x)   # 140.0
pcb_cy = 0.5 * (pcb_min_y + pcb_max_y)   # -90.0
pcb_w = pcb_max_x - pcb_min_x            # 100.0
pcb_h = pcb_max_y - pcb_min_y            # 100.0
pcb_thick = 1.51

pcb_clear = 0.4
wall = 2.4
floor_t = 2.0
standoff_h = 4.0
outer_r = 4.0

z_pcb_bot = floor_t + standoff_h         # 6.0 mm
z_pcb_top = z_pcb_bot + pcb_thick        # 7.51 mm
plate_gap = 5.0
z_plate_top = z_pcb_top + plate_gap      # 12.51 mm
plate_t = 1.5
z_plate_bot = z_plate_top - plate_t      # 11.01 mm

z_split = z_pcb_top + 1.0                # 8.51 mm
lip_h = 1.5
lip_t = 1.1

outer_w = pcb_w + 2 * (pcb_clear + wall) # 105.6 mm
outer_h = pcb_h + 2 * (pcb_clear + wall) # 105.6 mm
inner_w = pcb_w + 2 * pcb_clear          # 100.8 mm
inner_h = pcb_h + 2 * pcb_clear          # 100.8 mm

mount_holes = [
    (94.0, -44.0),
    (186.0, -44.0),
    (94.0, -136.0),
    (186.0, -136.0),
]

switch_centers = [
    (122.66, -63.16), (141.71, -63.16),
    (103.61, -82.21), (122.66, -82.21), (141.71, -82.21),
    (103.61, -101.26), (122.66, -101.26), (141.71, -101.26),
    (103.61, -120.31), (122.66, -120.31), (141.71, -120.31),
]
mx_cutout = 14.0
enc_center = (102.70, -62.58)
enc_cutout = 13.5  # clears EC11 body cleanly

pico_cx = 166.995
usb_w = 12.5
usb_h = 7.0
pico_win_x0, pico_win_x1 = 155.0, 179.0
pico_win_y0, pico_win_y1 = -93.0, -41.0

# Kovryth brand symbol parameters & helper (256x256 SVG -> centered CAD mm)
kovryth_top_cx, kovryth_top_cy = 167.0, -114.0
kovryth_top_h = 22.0
kovryth_bot_h = 34.0
kovryth_deboss = 0.45

_KOVRYTH_SVG_POLYS = [
    [(48, 44), (84, 28), (84, 228), (48, 212)],                     # left chamfered pillar
    [(100, 112), (184, 28), (216, 44), (138, 122), (100, 122)],     # upper swept wing
    [(100, 134), (138, 134), (216, 212), (184, 228), (100, 144)],   # lower swept wing
    [(154, 128), (184, 98), (214, 128), (184, 158)],                # central keystone diamond
]

def build_kovryth_sketch(cx: float, cy: float, target_h: float, mirror_x: bool = False):
    scale = target_h / 200.0
    x_sign = -1.0 if mirror_x else 1.0
    for poly in _KOVRYTH_SVG_POLYS:
        pts = [
            (cx + x_sign * (px - 132.0) * scale, cy + (128.0 - py) * scale)
            for (px, py) in poly
        ]
        Polygon(*pts)

# ==================== 1. BOTTOM CASE ====================
with BuildPart() as bot_bp:
    with BuildSketch(Plane.XY):
        with Locations((pcb_cx, pcb_cy)):
            RectangleRounded(outer_w, outer_h, outer_r)
    extrude(amount=z_split)

    with BuildSketch(Plane.XY.offset(floor_t)):
        with Locations((pcb_cx, pcb_cy)):
            RectangleRounded(inner_w, inner_h, max(1.0, outer_r - wall))
    extrude(amount=z_split - floor_t + 0.1, mode=Mode.SUBTRACT)

    with BuildSketch(Plane.XY.offset(z_split)):
        with Locations((pcb_cx, pcb_cy)):
            RectangleRounded(inner_w + 2 * lip_t, inner_h + 2 * lip_t, max(1.5, outer_r - wall + lip_t))
            RectangleRounded(inner_w, inner_h, max(1.0, outer_r - wall), mode=Mode.SUBTRACT)
    extrude(amount=lip_h)

    with BuildSketch(Plane.XY.offset(floor_t)):
        with Locations(*mount_holes):
            Circle(radius=2.9)
    extrude(amount=standoff_h)

    with BuildSketch(Plane.XY.offset(floor_t - 0.5)):
        with Locations(*mount_holes):
            Circle(radius=0.95)
    extrude(amount=standoff_h + 1.0, mode=Mode.SUBTRACT)

    with Locations((pico_cx, pcb_max_y + pcb_clear + wall * 0.5, z_pcb_top + usb_h * 0.5 - 0.5)):
        Box(usb_w, wall + 4.0, usb_h, mode=Mode.SUBTRACT)

    chamfer(bot_bp.edges().filter_by(lambda e: e.center().Z < 0.01), length=0.6)

    # Deboss Kovryth symbol into bottom underside (mirrored for bottom viewing)
    with BuildSketch(Plane.XY.offset(-0.2)):
        build_kovryth_sketch(pcb_cx, pcb_cy, kovryth_bot_h, mirror_x=True)
    extrude(amount=kovryth_deboss + 0.2, mode=Mode.SUBTRACT)

bottom_case = bot_bp.part

# ==================== 2. TOP CASE / SWITCH PLATE ====================
top_h = z_plate_top - z_split
skirt_clear = 0.2

with BuildPart() as top_bp:
    with BuildSketch(Plane.XY.offset(z_split)):
        with Locations((pcb_cx, pcb_cy)):
            RectangleRounded(outer_w, outer_h, outer_r)
    extrude(amount=top_h)

    with BuildSketch(Plane.XY.offset(z_split - 0.1)):
        with Locations((pcb_cx, pcb_cy)):
            RectangleRounded(inner_w + 2 * (lip_t + skirt_clear), inner_h + 2 * (lip_t + skirt_clear), max(1.5, outer_r - wall + lip_t))
    extrude(amount=(z_plate_bot - z_split) + 0.1, mode=Mode.SUBTRACT)

    boss_h = z_plate_bot - z_pcb_top
    with BuildSketch(Plane.XY.offset(z_pcb_top)):
        with Locations(*mount_holes):
            Circle(radius=2.9)
    extrude(amount=boss_h + 0.1)

    with BuildSketch(Plane.XY.offset(z_plate_bot - 0.2)):
        with Locations(*switch_centers):
            Rectangle(mx_cutout, mx_cutout)
    extrude(amount=plate_t + 0.5, mode=Mode.SUBTRACT)

    # EC11 encoder body cutout
    with BuildSketch(Plane.XY.offset(z_plate_bot - 0.2)):
        with Locations(enc_center):
            Rectangle(enc_cutout, enc_cutout)
    extrude(amount=plate_t + 0.5, mode=Mode.SUBTRACT)

    pw_cx = 0.5 * (pico_win_x0 + pico_win_x1)
    pw_cy = 0.5 * (pico_win_y0 + pico_win_y1)
    pw_w = pico_win_x1 - pico_win_x0
    pw_h = pico_win_y1 - pico_win_y0
    with BuildSketch(Plane.XY.offset(z_plate_bot - 0.2)):
        with Locations((pw_cx, pw_cy)):
            RectangleRounded(pw_w, pw_h, 2.0)
    extrude(amount=plate_t + 0.5, mode=Mode.SUBTRACT)

    with Locations((pico_cx, pcb_max_y + pcb_clear + wall * 0.5, z_pcb_top + usb_h * 0.5 - 0.5)):
        Box(usb_w, wall + 4.0, usb_h, mode=Mode.SUBTRACT)

    with BuildSketch(Plane.XY.offset(z_pcb_top - 0.2)):
        with Locations(*mount_holes):
            Circle(radius=1.15)
    extrude(amount=(z_plate_top - z_pcb_top) + 0.5, mode=Mode.SUBTRACT)

    with BuildSketch(Plane.XY.offset(z_plate_top - 1.6)):
        with Locations(*mount_holes):
            Circle(radius=2.15)
    extrude(amount=2.0, mode=Mode.SUBTRACT)

    chamfer(top_bp.edges().filter_by(lambda e: abs(e.center().Z - z_plate_top) < 0.01 and e.length > 20), length=0.6)

    # Deboss Kovryth symbol into front-right top deck
    with BuildSketch(Plane.XY.offset(z_plate_top - kovryth_deboss)):
        build_kovryth_sketch(kovryth_top_cx, kovryth_top_cy, kovryth_top_h, mirror_x=False)
    extrude(amount=kovryth_deboss + 0.2, mode=Mode.SUBTRACT)

top_case = top_bp.part

# ==================== 3. EC11 ENCODER KNOB ====================
knob_d = 18.0
knob_r = knob_d * 0.5
knob_h = 14.0
shaft_d = 6.2
shaft_r = shaft_d * 0.5
flat_from_center = 1.6
bore_depth = 10.0

with BuildPart() as knob_bp:
    Cylinder(radius=knob_r, height=knob_h, align=(Align.CENTER, Align.CENTER, Align.MIN))
    chamfer(knob_bp.edges().filter_by(lambda e: abs(e.center().Z - knob_h) < 0.01), length=0.9)
    chamfer(knob_bp.edges().filter_by(lambda e: e.center().Z < 0.01), length=0.6)

    with Locations((0, 0, 1.5)):
        with PolarLocations(radius=knob_r + 0.35, count=24):
            Cylinder(radius=0.65, height=knob_h - 3.0, align=(Align.CENTER, Align.CENTER, Align.MIN), mode=Mode.SUBTRACT)

    with Locations((0, knob_r * 0.58, knob_h - 0.7)):
        Box(1.4, 5.0, 1.5, mode=Mode.SUBTRACT)

    with BuildSketch(Plane.XY):
        Circle(radius=shaft_r)
        with Locations((0, flat_from_center + shaft_r)):
            Rectangle(shaft_d + 2.0, shaft_d, mode=Mode.SUBTRACT)
    extrude(amount=bore_depth, mode=Mode.SUBTRACT)

knob_proto = knob_bp.part
knob_placed = knob_proto.translate((enc_center[0], enc_center[1], z_plate_top + 2.0))

# ==================== 4. 1U CHERRY MX KEYCAPS (x11) ====================
cap_base = 18.0
cap_top = 13.6
cap_h = 8.5
cap_wall = 1.5
stem_outer_d = 5.5
stem_depth = 4.2
cross_len = 4.15
cross_w_x = 1.30
cross_w_y = 1.18

with BuildPart() as cap_bp:
    with BuildSketch(Plane.XY):
        RectangleRounded(cap_base, cap_base, 1.6)
    with BuildSketch(Plane.XY.offset(cap_h)):
        RectangleRounded(cap_top, cap_top, 2.0)
    loft()

    with Locations((0, 0, cap_h + 21.0)):
        Sphere(radius=21.7, mode=Mode.SUBTRACT)

    with BuildSketch(Plane.XY):
        RectangleRounded(cap_base - 2 * cap_wall, cap_base - 2 * cap_wall, 1.0)
    with BuildSketch(Plane.XY.offset(cap_h - cap_wall - 0.6)):
        RectangleRounded(cap_top - 2 * cap_wall, cap_top - 2 * cap_wall, 1.2)
    loft(mode=Mode.SUBTRACT)

    stem_start_z = 0.6
    stem_h = (cap_h - cap_wall - 0.4) - stem_start_z
    with Locations((0, 0, stem_start_z)):
        Cylinder(radius=stem_outer_d * 0.5, height=stem_h, align=(Align.CENTER, Align.CENTER, Align.MIN))

    with BuildSketch(Plane.XY.offset(stem_start_z - 0.1)):
        Rectangle(cross_len, cross_w_x)
        Rectangle(cross_w_y, cross_len)
    extrude(amount=stem_depth + 0.1, mode=Mode.SUBTRACT)

    fillet(cap_bp.edges().filter_by(lambda e: e.center().Z > cap_h - 1.2 and e.length > 3.0), radius=0.5)

cap_proto = cap_bp.part
keycaps = [cap_proto.translate((cx, cy, z_plate_top + 2.0)) for (cx, cy) in switch_centers]

all_solids = [bottom_case, top_case, knob_placed] + keycaps
print(f"Total solids in full assembly: {len(all_solids)}")
result = Compound(all_solids)
