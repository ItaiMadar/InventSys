#pragma once

#include <cstdint>

namespace ProjectConfig {
// Test mode enables a simulated RFID card and reduces brightness.
// Power the strip from an external 5V supply.
constexpr bool TEST_MODE = false;

// Physical strip layout (one 300-LED roll):
//   LED 0            status indicator (green = on and working)
//   LEDs 1..281      15 rows of 15 grid LEDs, zigzagging, with 4 unlit
//                    wrap LEDs between each pair of rows
//   LEDs 282..299    leftover at the end of the roll, always off
constexpr int LED_COUNT = 300;
constexpr int STATUS_LED_INDEX = 0;
constexpr int GRID_FIRST_LED = 1;
constexpr int GRID_WIDTH = 15;
constexpr int GRID_HEIGHT = 15;
constexpr int WRAP_LED_COUNT = 4;
constexpr int BOARD_CELL_COUNT = GRID_WIDTH * GRID_HEIGHT; // 225
constexpr int GRID_LAST_LED = GRID_FIRST_LED +
    (GRID_HEIGHT - 1) * (GRID_WIDTH + WRAP_LED_COUNT) + GRID_WIDTH - 1; // 281
static_assert(GRID_LAST_LED < LED_COUNT, "Grid does not fit on the strip");
constexpr int LED_STRIP_COUNT = 1;
constexpr uint8_t LED_BRIGHTNESS = TEST_MODE ? 20 : 40; // Scale 0..255

constexpr uint8_t COLOR_COUNT = 6;
constexpr uint8_t DEFAULT_COLOR = 0;
enum ColorIndex : uint8_t { COLOR_WHITE=0, RED, GREEN, BLUE, YELLOW, PURPLE };
constexpr uint32_t COOLDOWN_TIME_SECONDS = 1;
constexpr uint32_t SESSION_TIMEOUT_SECONDS = 30;
constexpr uint32_t COOLDOWN_TIME_MS = COOLDOWN_TIME_SECONDS * 1000UL;
constexpr uint32_t SESSION_TIMEOUT_MS = SESSION_TIMEOUT_SECONDS * 1000UL;
constexpr uint32_t FLASH_INTERVAL_MS = 350;
// Soft flash: the preview LED pulses between full and this % of the selected
// color, so the strip's current draw (and any supply sag) barely changes.
constexpr uint8_t FLASH_DIM_PERCENT = 35;
constexpr uint32_t COOLDOWN_NOTICE_MS = 1500;

// 1 wired button: tap = next color, hold >=850 ms = confirm.
constexpr uint32_t BUTTON_DEBOUNCE_MS = 35;
constexpr uint32_t BUTTON_CONFIRM_HOLD_MS = 850;
constexpr uint16_t ADC_HYSTERESIS = 25; // raw ESP32 ADC counts

constexpr bool PERSISTENCE_ENABLED = true;
constexpr bool ENABLE_SERIAL_TEST_TAG = TEST_MODE; // 't' in Serial Monitor
constexpr uint32_t DISPLAY_MIN_UPDATE_MS = 120;

// First row (y=0) runs right-to-left from the TOP-RIGHT DIN corner.
// Each successive physical row reverses direction (serpentine wiring).
// Set SERPENTINE_ROWS to false if every row runs in the same direction.
constexpr bool SERPENTINE_ROWS = true;
constexpr bool FIRST_ROW_LEFT_TO_RIGHT = false; // Strip enters at the top-right corner.
}
