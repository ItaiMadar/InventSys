# Physical r/place LED grid

One 300-LED strip on GPIO 4, laid out as:

```text
LED 0            status indicator: green = on and working, red = error
LEDs 1..281      15 x 15 grid, zigzag rows, 4 unlit wrap LEDs between rows
LEDs 282..299    leftover at the end of the roll, always off
```

Row-by-row physical indices (x = column, zero-based):

```text
row 0:   15 ... 1   (x 0 -> 14)    wrap: 16..19   (enters top-right)
row 1:   20 ... 34  (x 0 -> 14)    wrap: 35..38
row 2:   53 ... 39                 wrap: 54..57
...
row 14: 281 ... 267                then 282..299 unused
```

Formula: `1 + y * 19 + (y % 2 ? x : 14 - x)`. The strip enters at the
top-right (`FIRST_ROW_LEFT_TO_RIGHT = false`). Set `SERPENTINE_ROWS = false`
if all rows run the same direction. Layout constants live in `ProjectConfig.h`.

The X potentiometer on GPIO 34 selects the column; the Y potentiometer on
GPIO 35 selects the row. Selection begins after an RFID card is accepted.
Coordinates are zero-based internally; the OLED shows them starting at 1.
Logical storage is `board[y * 15 + x]` (225 cells).

Tap the button to change color; hold it for 850 ms to commit.
`TEST_MODE = true` enables the Serial Monitor `t` simulated card and lower
brightness. Snapshots saved by the old 16 x 16 layout are ignored.

The sketch requires the ESP32 Arduino core and the MFRC522, Adafruit NeoPixel,
Adafruit GFX, and Adafruit SSD1306 libraries. Power the strip with an external
5V supply and connect the supply ground to ESP32 ground.
