"""MacroDeck firmware (KMK / CircuitPython) for Raspberry Pi Pico / Pico W.

Pin mapping verified directly from pcb/manufacturing/hackpad_trading.net:
  - COL0..COL2: GP6, GP7, GP8
  - ROW0..ROW3: GP2, GP3, GP4, GP5
  - Diode orientation: ROW2COL (anode -> ROW, cathode -> switch -> COL)
  - EC11 Rotary Encoder (SW12): A=GP0, B=GP1, C=GND
  - EC11 Push Switch (SW12 S1/S2): matrix position (ROW0, COL0) via D12
"""

import board

from kmk.kmk_keyboard import KMKKeyboard
from kmk.keys import KC
from kmk.scanners import DiodeOrientation
from kmk.modules.encoder import EncoderHandler
from kmk.extensions.media_keys import MediaKeys

keyboard = KMKKeyboard()

# Extensions & modules
keyboard.extensions.append(MediaKeys())
encoder_handler = EncoderHandler()
keyboard.modules.append(encoder_handler)

# Matrix pin definitions (matching hackpad_trading.net)
keyboard.col_pins = (board.GP6, board.GP7, board.GP8)
keyboard.row_pins = (board.GP2, board.GP3, board.GP4, board.GP5)
keyboard.diode_orientation = DiodeOrientation.ROW2COL

# EC11 rotary encoder pins (common pin C -> GND)
encoder_handler.pins = ((board.GP0, board.GP1, None, False),)

# Encoder rotation: (CCW, CW, press_unused_since_wired_in_matrix)
encoder_handler.map = [
    ((KC.VOLD, KC.VOLU, KC.NO),),
]

# Keymap (4 rows x 3 cols = 12 positions)
# Customize any keycode below (e.g., KC.LCTL(KC.C), KC.F13..KC.F24, etc.)
keyboard.keymap = [
    [
        # ROW0: (COL0=ENC_SW/D12, COL1=SW1/D1, COL2=SW6/D2)
        KC.MUTE,            KC.LCTL(KC.C),      KC.LCTL(KC.V),
        # ROW1: (COL0=SW2/D3,    COL1=SW5/D4, COL2=SW3/D5)
        KC.LCTL(KC.Z),      KC.LCTL(KC.Y),      KC.LCTL(KC.S),
        # ROW2: (COL0=SW11/D6,   COL1=SW10/D7,COL2=SW7/D8)
        KC.MEDIA_PREV_TRACK, KC.MEDIA_PLAY_PAUSE, KC.MEDIA_NEXT_TRACK,
        # ROW3: (COL0=SW4/D9,    COL1=SW8/D10,COL2=SW9/D11)
        KC.LGUI(KC.D),      KC.LALT(KC.TAB),    KC.ENTER,
    ]
]

if __name__ == "__main__":
    keyboard.go()
