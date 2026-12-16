// Lines.cpp - Person 2: Bresenham + DDA, written by hand (no GL_LINES).
#include "Lines.h"
#include <cstdlib>     // abs
#include <cmath>       // lroundf
#include <algorithm>   // max, swap
#include <string>

std::vector<PixelStep> bresenhamLine(int x1, int y1, int x2, int y2)
{
    std::vector<PixelStep> steps;

    int dx = std::abs(x2 - x1);
    int dy = std::abs(y2 - y1);
    int sx = (x1 < x2) ? 1 : -1;      // direction of x
    int sy = (y1 < y2) ? 1 : -1;      // direction of y

    // steep line (|slope| > 1): swap the roles, so we always walk along
    // the "major" axis (the one that changes the most) one pixel at a time.
    bool steep = dy > dx;
    if (steep) std::swap(dx, dy);     // now dx = major length, dy = minor length

    int p = 2 * dy - dx;              // initial decision parameter
    int x = x1, y = y1;

    for (int i = 0; i <= dx; i++) {
        PixelStep s;
        s.x = x;
        s.y = y;
        s.param = (float)p;
        if (i == dx)
            s.note = "End point reached";
        else if (p < 0)
            s.note = "p = " + std::to_string(p) + " < 0 : keep the minor coordinate";
        else
            s.note = "p = " + std::to_string(p) + " >= 0 : move the minor coordinate";
        steps.push_back(s);

        if (p >= 0) {                 // move on the minor axis too
            if (steep) x += sx; else y += sy;
            p += 2 * (dy - dx);
        } else {
            p += 2 * dy;
        }
        if (steep) y += sy; else x += sx;   // always move on the major axis
    }
    return steps;
}

std::vector<PixelStep> ddaLine(int x1, int y1, int x2, int y2)
{
    std::vector<PixelStep> steps;

    int dx = x2 - x1;
    int dy = y2 - y1;
    int n = std::max(std::abs(dx), std::abs(dy));   // number of steps

    if (n == 0) {                                   // start == end : one pixel
        PixelStep s;
        s.x = x1; s.y = y1; s.param = (float)y1;
        s.note = "Single point";
        steps.push_back(s);
        return steps;
    }

    float xInc = (float)dx / n;       // one of them is exactly +-1
    float yInc = (float)dy / n;
    float x = (float)x1, y = (float)y1;
    bool xMajor = std::abs(dx) >= std::abs(dy);

    for (int i = 0; i <= n; i++) {
        PixelStep s;
        s.x = (int)std::lround(x);    // round to the nearest pixel
        s.y = (int)std::lround(y);
        s.param = xMajor ? y : x;     // exact minor coordinate (before rounding)
        s.note = std::string("step ") + std::to_string(i) + " : round(x, y)";
        steps.push_back(s);
        x += xInc;
        y += yInc;
    }
    return steps;
}
