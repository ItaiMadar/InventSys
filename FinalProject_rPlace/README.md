# Physical r/place LED grid

The strip contains 300 LEDs on GPIO 4: 15 rows of 16 usable LEDs,
three wrapping LEDs after each of those rows, and a final row of 15 usable
LEDs. That gives 255 selectable cells and 45 wrapping LEDs, which stay off.

The X potentiometer on GPIO 34 selects the column; the Y potentiometer on
GPIO 35 selects the row. Smoothing and hysteresis reduce flicker at cell
boundaries. Selection begins after an RFID card is accepted.

Coordinates are zero-based. Rows 0..14 have columns 0..15; row 15 has
columns 0..14 and is left-aligned. The X knob clamps to column 14 on the
last row. The OLED displays coordinates starting at 1. Logical storage
remains `board[y * 16 + x]` (256 slots); the absent cell stays OFF and
cannot be selected, committed, or restored with a color.

`LedGrid::stripIndex(x, y)` converts a usable cell to a physical index:

```text
row 0:    0 ... 15       wrapping: 16..18
row 1:   34 ... 19       wrapping: 35..37
row 2:   38 ... 53       wrapping: 54..56
...
row 14: 266 ... 281      wrapping: 282..284
row 15: 299 ... 285      no trailing wrapping LEDs
```

The default serpentine mapping is `y * 19 + (y % 2 ? rowLength - 1 - x : x)`.
Set `SERPENTINE_ROWS = false` if all rows run in the same direction.
Set `FIRST_ROW_LEFT_TO_RIGHT = false` if the first row starts at the right.
Both committed pixels and the flashing selection use the same mapping.

For manual backup, set `USE_MANUAL_TOPOLOGY = true` in `ProjectConfig.h`.
The `TOPOLOGY` array is fifteen `16, -3` pairs followed by `15`:

```cpp
constexpr int TOPOLOGY[] = {
    16, -3, 16, -3, 16, -3, 16, -3, 16, -3,
    16, -3, 16, -3, 16, -3, 16, -3, 16, -3,
    16, -3, 16, -3, 16, -3, 16, -3, 16, -3, 15};
```

Each positive entry defines a row's usable length; each negative entry skips
that many physical LEDs. Skips do not count as rows or change row direction.
Manual entries must describe 16 rows of 1..16 cells and exactly 300 physical
LEDs; invalid configurations fail at compile time. The flag defaults to
`false`, using the automatic wrapping formula. Short manual rows also clamp
knob selection and exclude absent cells from placement and rendering.

Tap the button to change color; hold it for 850 ms to commit. `TEST_MODE = true`
enables the Serial Monitor `t` simulated card and lower brightness, retaining
the full strip. Old rectangular snapshots are ignored after this change.

The sketch requires the ESP32 Arduino core and the MFRC522, Adafruit NeoPixel,
Adafruit GFX, and Adafruit SSD1306 libraries. Power the strip with an external
5V supply and connect the supply ground to ESP32 ground.

`tests/topology_checks.cpp` provides compile-time checks for all 255 usable
indices, all 45 wrapping indices, row direction, and invalid coordinates.
Compile it as C++14 or newer with the sketch folder on the include path,
for both topology flag values and both wiring direction settings.
