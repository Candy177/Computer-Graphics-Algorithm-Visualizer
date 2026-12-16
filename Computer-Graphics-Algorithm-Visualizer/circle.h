
#ifndef CIRCLE_H
#define CIRCLE_H

#include "MainEngine.h"
#include <vector>
#include <utility>

std::vector<PixelStep> midpointCircle(int cx, int cy, int r);

// Generate the 8 symmetric points
std::vector<std::pair<int, int>> plotCirclePoints(
    int cx, int cy, int x, int y
);

#endif




