/*
 * MacroDeck — High-Speed C++ Firmware for Raspberry Pi Pico W
 * Features:
 *   - 2 kHz debounced 4x3 matrix scanner (exact pinout from hackpad_trading.net)
 *   - Fast interrupt-driven EC11 rotary encoder (GP0/GP1, C->GND)
 *   - USB HID keyboard + consumer/media keys (wired, ultra-low latency)
 *   - Optional Bluetooth Low Energy (BLE) HID keyboard
 *   - Optional Wi-Fi Web Dashboard to view status & trigger macros wirelessly
 *
 * Build with: Arduino IDE + Earle Philhower "Raspberry Pi Pico/RP2040" core
 *   Board:             Raspberry Pi Pico W
 *   IP/Bluetooth Stack: IPv4 + Bluetooth  (required when ENABLE_BLE = 1)
 */

#include <Arduino.h>
#include "config.h"

#if ENABLE_USB_HID
  #include <Keyboard.h>
#endif

#if ENABLE_BLE
  #include <KeyboardBLE.h>
#endif

#if ENABLE_WIFI
  #include <WiFi.h>
  #include <WebServer.h>
  WebServer server(80);
#endif

// ==================== OUTPUT MODE ====================
enum OutputMode {
  MODE_USB = 0,
  MODE_BLE = 1
};
OutputMode currentMode = ENABLE_USB_HID ? MODE_USB : MODE_BLE;

// ==================== KEY DEFINITIONS ====================
struct MacroKey {
  const char* label;
  uint8_t modifier1;  // 0 if unused (e.g. KEY_LEFT_CTRL)
  uint8_t modifier2;  // 0 if unused (e.g. KEY_LEFT_ALT)
  uint8_t key;        // ASCII key or KEY_* constant
  bool isMedia;       // true for consumer/media key codes
  uint16_t mediaCode; // e.g. 0x00E2 for Mute
  const char* text;   // optional string to type + Enter (for TradingView timeframes)
};

// TradingView-ready keymap (matches pcb/manufacturing/hackpad_trading.net):
// ROW0: (COL0=ENC_SW/D12, COL1=SW1/D1,  COL2=SW6/D2)
// ROW1: (COL0=SW2/D3,    COL1=SW5/D4,  COL2=SW3/D5)
// ROW2: (COL0=SW11/D6,   COL1=SW10/D7, COL2=SW7/D8)
// ROW3: (COL0=SW4/D9,    COL1=SW8/D10, COL2=SW9/D11)
static const MacroKey KEYMAP[NUM_ROWS][NUM_COLS] = {
  {
    { "Reset View", KEY_LEFT_ALT,   0, 'r', 0, 0, nullptr }, // ENC_SW (D12): Alt+R
    { "Buy",        KEY_LEFT_SHIFT, 0, 'b', 0, 0, nullptr }, // SW1 (D1): Shift+B
    { "Sell",       KEY_LEFT_SHIFT, 0, 's', 0, 0, nullptr }, // SW6 (D2): Shift+S
  },
  {
    { "Trendline",  KEY_LEFT_ALT,   0, 't', 0, 0, nullptr }, // SW2 (D3): Alt+T
    { "H-Line",     KEY_LEFT_ALT,   0, 'h', 0, 0, nullptr }, // SW5 (D4): Alt+H
    { "V-Line",     KEY_LEFT_ALT,   0, 'v', 0, 0, nullptr }, // SW3 (D5): Alt+V
  },
  {
    { "1m Chart",   0,              0, 0,   0, 0, "1"     }, // SW11 (D6): type "1" + Enter
    { "5m Chart",   0,              0, 0,   0, 0, "5"     }, // SW10 (D7): type "5" + Enter
    { "15m Chart",  0,              0, 0,   0, 0, "15"    }, // SW7 (D8): type "15" + Enter
  },
  {
    { "Undo",       KEY_LEFT_CTRL,  0, 'z', 0, 0, nullptr }, // SW4 (D9): Ctrl+Z
    { "Alert",      KEY_LEFT_ALT,   0, 'a', 0, 0, nullptr }, // SW8 (D10): Alt+A
    { "Save Chart", KEY_LEFT_CTRL,  0, 's', 0, 0, nullptr }, // SW9 (D11): Ctrl+S
  }
};

static const uint16_t CONSUMER_VOL_UP   = 0x00E9;
static const uint16_t CONSUMER_VOL_DOWN = 0x00EA;

// ==================== STATE ====================
bool keyState[NUM_ROWS][NUM_COLS] = {};
bool lastRawState[NUM_ROWS][NUM_COLS] = {};
uint32_t lastDebounceMs[NUM_ROWS][NUM_COLS] = {};

volatile int8_t encDelta = 0;
volatile uint8_t encPrev = 0;
uint32_t lastScanUs = 0;
uint32_t totalKeypresses = 0;

// Quadrature lookup table for clean EC11 decoding
static const int8_t ENC_TABLE[16] = {
   0, -1,  1,  0,
   1,  0,  0, -1,
  -1,  0,  0,  1,
   0,  1, -1,  0
};

void encoderISR() {
  uint8_t cur = (digitalRead(ENC_A_PIN) << 1) | digitalRead(ENC_B_PIN);
  uint8_t idx = (encPrev << 2) | cur;
  encDelta += ENC_TABLE[idx];
  encPrev = cur;
}

// ==================== HID SEND HELPERS ====================
void sendConsumer(uint16_t code) {
#if ENABLE_USB_HID
  if (currentMode == MODE_USB) {
    Keyboard.consumerPress(code);
    delay(5);
    Keyboard.consumerRelease();
    return;
  }
#endif
#if ENABLE_BLE
  if (currentMode == MODE_BLE) {
    KeyboardBLE.consumerPress(code);
    delay(5);
    KeyboardBLE.consumerRelease();
  }
#endif
}

void sendCombo(uint8_t mod1, uint8_t mod2, uint8_t key) {
#if ENABLE_USB_HID
  if (currentMode == MODE_USB) {
    if (mod1) Keyboard.press(mod1);
    if (mod2) Keyboard.press(mod2);
    Keyboard.press(key);
    delay(5);
    Keyboard.releaseAll();
    return;
  }
#endif
#if ENABLE_BLE
  if (currentMode == MODE_BLE) {
    if (mod1) KeyboardBLE.press(mod1);
    if (mod2) KeyboardBLE.press(mod2);
    KeyboardBLE.press(key);
    delay(5);
    KeyboardBLE.releaseAll();
  }
#endif
}

void triggerMacro(const MacroKey& mk) {
  totalKeypresses++;
  if (mk.isMedia) {
    sendConsumer(mk.mediaCode);
    return;
  }
  if (mk.text != nullptr) {
#if ENABLE_USB_HID
    if (currentMode == MODE_USB) {
      Keyboard.print(mk.text);
      Keyboard.write(KEY_RETURN);
      return;
    }
#endif
#if ENABLE_BLE
    if (currentMode == MODE_BLE) {
      KeyboardBLE.print(mk.text);
      KeyboardBLE.write(KEY_RETURN);
    }
#endif
    return;
  }
  sendCombo(mk.modifier1, mk.modifier2, mk.key);
}

// ==================== MATRIX SCAN (ROW2COL) ====================
void scanMatrix() {
  uint32_t nowMs = millis();
  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    digitalWrite(ROW_PINS[r], HIGH);
    delayMicroseconds(5); // Let line settle

    for (uint8_t c = 0; c < NUM_COLS; c++) {
      bool raw = (digitalRead(COL_PINS[c]) == HIGH);
      if (raw != lastRawState[r][c]) {
        lastDebounceMs[r][c] = nowMs;
        lastRawState[r][c] = raw;
      }
      if ((nowMs - lastDebounceMs[r][c]) >= DEBOUNCE_MS) {
        if (raw != keyState[r][c]) {
          keyState[r][c] = raw;
          if (raw) {
            triggerMacro(KEYMAP[r][c]);
          }
        }
      }
    }

    digitalWrite(ROW_PINS[r], LOW);
  }
}

void handleEncoder() {
  noInterrupts();
  int8_t d = encDelta;
  encDelta = 0;
  interrupts();

  // Most EC11 encoders produce 2 or 4 transitions per detent
  static int8_t acc = 0;
  acc += d;
  if (acc >= 2) {
    acc = 0;
    sendCombo(KEY_LEFT_CTRL, 0, '='); // Chart Zoom In (TradingView)
  } else if (acc <= -2) {
    acc = 0;
    sendCombo(KEY_LEFT_CTRL, 0, '-'); // Chart Zoom Out (TradingView)
  }
}

// ==================== WI-FI WEB DASHBOARD ====================
#if ENABLE_WIFI
void handleRoot() {
  String html = F(
    "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>"
    "<title>MacroDeck</title>"
    "<style>body{font-family:sans-serif;background:#111;color:#eee;max-width:460px;margin:24px auto;padding:0 16px}"
    ".grid{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin:16px 0}"
    "button{padding:14px 8px;border:0;border-radius:8px;background:#222;color:#fff;font-size:14px;cursor:pointer}"
    "button:active{background:#0a84ff}.row{display:flex;gap:10px;margin:10px 0}</style></head><body>"
    "<h2>MacroDeck</h2><p>Mode: <b>"
  );
  html += (currentMode == MODE_USB ? "USB HID" : "Bluetooth HID");
  html += "</b> | Keypresses: <b>" + String(totalKeypresses) + "</b></p>";

  html += "<div class='row'>"
          "<button onclick=\"fetch('/mode?m=usb').then(()=>location.reload())\">USB Mode</button>"
          "<button onclick=\"fetch('/mode?m=ble').then(()=>location.reload())\">BLE Mode</button>"
          "</div><div class='grid'>";

  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    for (uint8_t c = 0; c < NUM_COLS; c++) {
      html += "<button onclick=\"fetch('/key?r=" + String(r) + "&c=" + String(c) + "')\">";
      html += KEYMAP[r][c].label;
      html += "</button>";
    }
  }
  html += "</div><div class='row'>"
          "<button onclick=\"fetch('/vol?d=-1')\">Zoom -</button>"
          "<button onclick=\"fetch('/vol?d=1')\">Zoom +</button>"
          "</div></body></html>";
  server.send(200, "text/html", html);
}

void setupWiFi() {
#if WIFI_AP_MODE
  WiFi.softAP(WIFI_SSID, WIFI_PASSWORD);
#else
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
#endif
  server.on("/", handleRoot);
  server.on("/key", []() {
    int r = server.arg("r").toInt();
    int c = server.arg("c").toInt();
    if (r >= 0 && r < NUM_ROWS && c >= 0 && c < NUM_COLS) {
      triggerMacro(KEYMAP[r][c]);
    }
    server.send(200, "text/plain", "OK");
  });
  server.on("/vol", []() {
    int d = server.arg("d").toInt();
    sendCombo(KEY_LEFT_CTRL, 0, d >= 0 ? '=' : '-');
    server.send(200, "text/plain", "OK");
  });
  server.on("/mode", []() {
    String m = server.arg("m");
#if ENABLE_USB_HID
    if (m == "usb") currentMode = MODE_USB;
#endif
#if ENABLE_BLE
    if (m == "ble") currentMode = MODE_BLE;
#endif
    server.send(200, "text/plain", currentMode == MODE_USB ? "USB" : "BLE");
  });
  server.begin();
}
#endif

// ==================== SETUP & LOOP ====================
void setup() {
  for (uint8_t r = 0; r < NUM_ROWS; r++) {
    pinMode(ROW_PINS[r], OUTPUT);
    digitalWrite(ROW_PINS[r], LOW);
  }
  for (uint8_t c = 0; c < NUM_COLS; c++) {
    pinMode(COL_PINS[c], INPUT_PULLDOWN);
  }

  pinMode(ENC_A_PIN, INPUT_PULLUP);
  pinMode(ENC_B_PIN, INPUT_PULLUP);
  encPrev = (digitalRead(ENC_A_PIN) << 1) | digitalRead(ENC_B_PIN);
  attachInterrupt(digitalPinToInterrupt(ENC_A_PIN), encoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(ENC_B_PIN), encoderISR, CHANGE);

#if ENABLE_USB_HID
  Keyboard.begin();
#endif

#if ENABLE_BLE
  KeyboardBLE.begin(BLE_DEVICE_NAME);
#endif

#if ENABLE_WIFI
  setupWiFi();
#endif
}

void loop() {
  uint32_t nowUs = micros();
  if ((nowUs - lastScanUs) >= SCAN_INTERVAL_US) {
    lastScanUs = nowUs;
    scanMatrix();
    handleEncoder();
  }

#if ENABLE_WIFI
  server.handleClient();
#endif
}
