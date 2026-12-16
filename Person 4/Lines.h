#ifndef LINES_H
#define LINES_H

#include <string>
#include <vector>

struct PixelStep {
    int x, y;          // البكسل اللي اتختار في الخطوة دي
    float param;       // Bresenham: p  |  DDA: error  |  Circle: p
    std::string note;  // وصف الخطوة
};

std::vector<PixelStep> bresenhamLine(int x1, int y1, int x2, int y2);
std::vector<PixelStep> ddaLine(int x1, int y1, int x2, int y2);

#endif

