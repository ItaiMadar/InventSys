#pragma once

// Pin assignments from the supplied Fritzing 2-potentiometer diagram.
// constexpr assignments are global; all hardware initialization is in begin().
namespace HardwarePins {
constexpr int RFID_SS = 27;
constexpr int RFID_RST = 26;
constexpr int RFID_SCK = 18;
constexpr int RFID_MOSI = 23;
constexpr int RFID_MISO = 19;

constexpr int OLED_SDA = 21;
constexpr int OLED_SCL = 22;

constexpr int CONFIRM_BUTTON = 32;
constexpr int POSITION_X = 34; // X dial (ADC2: needs WiFi/BT off)
constexpr int POSITION_Y = 35; // Y dial

// Proposed LED data connection, NOT part of the original Fritzing diagram.
constexpr int LED_DATA = 4;
}
