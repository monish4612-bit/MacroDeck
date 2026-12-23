#pragma once

// ==================== CONNECTIVITY OPTIONS ====================
// Set to 1 to enable, 0 to disable.
// Note: In Arduino IDE (Earle Philhower RP2040 core), enable:
//   Tools -> Board -> Raspberry Pi Pico W
//   Tools -> IP/Bluetooth Stack -> "IPv4 + Bluetooth" (when ENABLE_BLE = 1)
#define ENABLE_USB_HID  1   // Wired USB keyboard + media keys (fastest, lowest latency)
#define ENABLE_BLE      1   // Bluetooth Low Energy HID keyboard ("MacroDeck BLE")
#define ENABLE_WIFI     1   // Wi-Fi web panel to trigger macros & view status

// ==================== WI-FI SETTINGS ====================
// Replace with your Wi-Fi credentials before flashing, or leave AP mode enabled.
#define WIFI_AP_MODE    1                 // 1 = Pico W creates its own Wi-Fi hotspot
#define WIFI_SSID       "MacroDeck-AP"    // AP SSID (or your home Wi-Fi name if AP_MODE=0)
#define WIFI_PASSWORD   "macrodeck123"    // Min 8 chars for AP mode

// ==================== BLE SETTINGS ====================
#define BLE_DEVICE_NAME "MacroDeck"

// ==================== HARDWARE PINOUT (from hackpad_trading.net) ====================
// Diode orientation: ROW2COL (anode -> ROW, cathode -> switch -> COL)
// Drive ROW HIGH, read COL with INPUT_PULLDOWN.
static const uint8_t NUM_ROWS = 4;
static const uint8_t NUM_COLS = 3;

static const uint8_t ROW_PINS[NUM_ROWS] = { 2, 3, 4, 5 };  // GP2..GP5
static const uint8_t COL_PINS[NUM_COLS] = { 6, 7, 8 };     // GP6..GP8

// EC11 Rotary Encoder (SW12) — common pin C connected to GND
static const uint8_t ENC_A_PIN = 0;  // GP0
static const uint8_t ENC_B_PIN = 1;  // GP1
// Note: EC11 push switch (S1/S2) is wired in the matrix at (ROW0, COL0) via D12.

// ==================== TIMING ====================
static const uint32_t DEBOUNCE_MS = 5;       // Per-key debounce window (ms)
static const uint32_t SCAN_INTERVAL_US = 500; // 2 kHz matrix scan rate
