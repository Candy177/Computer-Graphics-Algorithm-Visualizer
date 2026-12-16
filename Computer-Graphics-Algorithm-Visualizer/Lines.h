
#ifndef LINES_H
#define LINES_H

#include <vector>
#include "MainEngine.h"   // PixelStep is defined there (do NOT redefine it)

// Bresenham line, all slopes and directions. Each step = one chosen pixel,
// param = decision parameter p, note = short explanation for the screen.
std::vector<PixelStep> bresenhamLine(int x1, int y1, int x2, int y2);

// DDA line, all slopes and directions. param = exact (un-rounded) value of
// the minor coordinate before rounding.
std::vector<PixelStep> ddaLine(int x1, int y1, int x2, int y2);

#endif
