#pragma once

#include "ProjectConfig.h"

namespace LedGrid {
constexpr bool validTopology() {
  int rows = 0;
  int physicalCount = 0;
  for (int entry : ProjectConfig::TOPOLOGY) {
    if (entry == 0 || entry > ProjectConfig::GRID_WIDTH ||
        entry < -ProjectConfig::LED_COUNT) return false;
    if (entry > 0) ++rows;
    physicalCount += entry > 0 ? entry : -entry;
  }
  return rows == ProjectConfig::GRID_HEIGHT &&
         physicalCount == ProjectConfig::LED_COUNT;
}
static_assert(!ProjectConfig::USE_MANUAL_TOPOLOGY || validTopology(),
              "TOPOLOGY must describe 16 rows of 1..16 cells and 300 physical LEDs");
static_assert((ProjectConfig::GRID_HEIGHT - 1) *
                  (ProjectConfig::GRID_WIDTH + ProjectConfig::WRAP_LED_COUNT) +
                  ProjectConfig::LAST_ROW_WIDTH == ProjectConfig::LED_COUNT,
              "Automatic topology must cover the physical strip");

constexpr int rowLength(int y) {
  if (y < 0 || y >= ProjectConfig::GRID_HEIGHT) return 0;
  if (!ProjectConfig::USE_MANUAL_TOPOLOGY)
    return y == ProjectConfig::GRID_HEIGHT - 1
        ? ProjectConfig::LAST_ROW_WIDTH : ProjectConfig::GRID_WIDTH;
  int row = 0;
  for (int entry : ProjectConfig::TOPOLOGY) {
    if (entry > 0 && row++ == y) return entry;
  }
  return 0;
}

constexpr bool validCell(int x, int y) {
  return x >= 0 && x < rowLength(y);
}

constexpr int rowStart(int y) {
  if (y < 0 || y >= ProjectConfig::GRID_HEIGHT) return -1;
  if (!ProjectConfig::USE_MANUAL_TOPOLOGY)
    return y * (ProjectConfig::GRID_WIDTH + ProjectConfig::WRAP_LED_COUNT);
  int row = 0;
  int offset = 0;
  for (int entry : ProjectConfig::TOPOLOGY) {
    if (entry > 0 && row++ == y) return offset;
    offset += entry > 0 ? entry : -entry;
  }
  return -1;
}

// Logical storage is board[y * 16 + x]. Short rows are left-aligned.
// Wrapping LEDs have no logical cell; invalid cells return -1.
constexpr int stripIndex(int x, int y) {
  if (!validCell(x, y)) return -1;
  const bool forward = (!ProjectConfig::SERPENTINE_ROWS || y % 2 == 0) ==
                       ProjectConfig::FIRST_ROW_LEFT_TO_RIGHT;
  return rowStart(y) + (forward ? x : rowLength(y) - 1 - x);
}
}  // namespace LedGrid
