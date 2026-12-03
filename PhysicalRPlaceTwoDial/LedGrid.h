#pragma once

#include "ProjectConfig.h"

// Maps logical grid cells (x, y) to physical LED indices on the strip.
// Logical storage is board[y * GRID_WIDTH + x]; (0, 0) is the first grid LED.
namespace LedGrid {
constexpr int rowLength(int y) {
  return (y >= 0 && y < ProjectConfig::GRID_HEIGHT) ? ProjectConfig::GRID_WIDTH : 0;
}

constexpr bool validCell(int x, int y) {
  return x >= 0 && x < rowLength(y);
}

// First physical LED of row y (the end the strip enters the row from).
constexpr int rowStart(int y) {
  return ProjectConfig::GRID_FIRST_LED +
         y * (ProjectConfig::GRID_WIDTH + ProjectConfig::WRAP_LED_COUNT);
}

// Rows zigzag: even rows run in the first-row direction, odd rows reverse.
// Wrap LEDs, the status LED and leftover LEDs have no cell; invalid -> -1.
constexpr int stripIndex(int x, int y) {
  if (!validCell(x, y)) return -1;
  const bool forward = (!ProjectConfig::SERPENTINE_ROWS || y % 2 == 0) ==
                       ProjectConfig::FIRST_ROW_LEFT_TO_RIGHT;
  return rowStart(y) + (forward ? x : ProjectConfig::GRID_WIDTH - 1 - x);
}

static_assert(rowStart(0) == 1, "First grid LED follows the status LED");
static_assert(rowStart(ProjectConfig::GRID_HEIGHT - 1) +
                  ProjectConfig::GRID_WIDTH - 1 == ProjectConfig::GRID_LAST_LED,
              "Row mapping must end at GRID_LAST_LED");
}  // namespace LedGrid
