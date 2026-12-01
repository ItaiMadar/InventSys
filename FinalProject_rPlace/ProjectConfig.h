#pragma once

#include <cstdint>

namespace ProjectConfig {
// Test mode enables a simulated RFID card and reduces brightness; the grid
// strip always contains 300 LEDs. Power the grid from an external 5V supply.
constexpr bool TEST_MODE = false;
constexpr int GRID_WIDTH = 16;
constexpr int GRID_HEIGHT = 16;
constexpr int BOARD_CELL_COUNT = GRID_WIDTH * GRID_HEIGHT; // Includes one empty cell.
constexpr int LED_COUNT = 300; // 255 usable LEDs + 45 wrapping LEDs.
constexpr int WRAP_LED_COUNT = 3;
constexpr int LAST_ROW_WIDTH = 15;

// Positive entries define rows; negative entries skip physical strip LEDs.
constexpr bool USE_MANUAL_TOPOLOGY = false;
constexpr int TOPOLOGY[] = {
    16, -3, 16, -3, 16, -3, 16, -3, 16, -3,
    16, -3, 16, -3, 16, -3, 16, -3, 16, -3,
    16, -3, 16, -3, 16, -3, 16, -3, 16, -3, 15};
constexpr int LED_STRIP_COUNT = 1;
constexpr uint8_t LED_BRIGHTNESS = TEST_MODE ? 20 : 40; // Scale 0..255

constexpr uint8_t COLOR_COUNT = 6;
constexpr uint8_t DEFAULT_COLOR = 0;
enum ColorIndex : uint8_t { COLOR_WHITE=0, RED, GREEN, BLUE, YELLOW, PURPLE };
constexpr uint32_t COOLDOWN_TIME_SECONDS = 60;
constexpr uint32_t SESSION_TIMEOUT_SECONDS = 30;
constexpr uint32_t COOLDOWN_TIME_MS = COOLDOWN_TIME_SECONDS * 1000UL;
constexpr uint32_t SESSION_TIMEOUT_MS = SESSION_TIMEOUT_SECONDS * 1000UL;
constexpr uint32_t FLASH_INTERVAL_MS = 350;
constexpr uint32_t COOLDOWN_NOTICE_MS = 1500;

// 1 wired button: tap = next color, hold >=850 ms = confirm.
constexpr uint32_t BUTTON_DEBOUNCE_MS = 35;
constexpr uint32_t BUTTON_CONFIRM_HOLD_MS = 850;
constexpr uint16_t ADC_HYSTERESIS = 25; // raw ESP32 ADC counts

constexpr bool PERSISTENCE_ENABLED = true;
constexpr bool ENABLE_SERIAL_TEST_TAG = TEST_MODE; // 't' in Serial Monitor
constexpr uint32_t DISPLAY_MIN_UPDATE_MS = 120;

// First row (y=0) runs left-to-right from the TOP-LEFT DIN corner.
// Each successive physical row reverses direction (serpentine wiring).
// Set SERPENTINE_ROWS to false if every row runs in the same direction.
constexpr bool SERPENTINE_ROWS = true;
constexpr bool FIRST_ROW_LEFT_TO_RIGHT = true;
}
