#include "Lines.h"
#include <cmath>
#include <cstdlib>
#include <sstream>

// كل الميول والاتجاهات: sx و sy بيحددوا الاتجاه، و steep بيحدد المحور الأساسي
std::vector<PixelStep> bresenhamLine(int x1, int y1, int x2, int y2) {
    std::vector<PixelStep> steps;
    int dx = std::abs(x2 - x1), dy = std::abs(y2 - y1);
    int sx = (x2 >= x1) ? 1 : -1;
    int sy = (y2 >= y1) ? 1 : -1;
    bool steep = dy > dx;                  // |m| > 1
    int major = steep ? dy : dx;
    int minor = steep ? dx : dy;
    int p = 2 * minor - major;
    int x = x1, y = y1;

    for (int i = 0; i <= major; i++) {
        std::ostringstream note;
        note << "(" << x << ", " << y << ")  p = " << p;
        if (i < major)
            note << (p < 0 ? "  -> straight" : "  -> diagonal");
        PixelStep s = { x, y, (float)p, note.str() };
        steps.push_back(s);

        if (p >= 0) {                      // خطوة على المحور التاني
            if (steep) x += sx; else y += sy;
            p -= 2 * major;
        }
        if (steep) y += sy; else x += sx;  // خطوة على المحور الأساسي
        p += 2 * minor;
    }
    return steps;
}

std::vector<PixelStep> ddaLine(int x1, int y1, int x2, int y2) {
    std::vector<PixelStep> steps;
    int dx = x2 - x1, dy = y2 - y1;
    int n = std::abs(dx) > std::abs(dy) ? std::abs(dx) : std::abs(dy);
    float xInc = n ? (float)dx / n : 0.0f;
    float yInc = n ? (float)dy / n : 0.0f;

    for (int i = 0; i <= n; i++) {
        float x = x1 + i * xInc, y = y1 + i * yInc;
        int px = (int)std::floor(x + 0.5f), py = (int)std::floor(y + 0.5f);
        // الفرق بين القيمة الحقيقية والبكسل المختار على المحور التاني
        float error = std::abs(dx) >= std::abs(dy) ? y - py : x - px;
        std::ostringstream note;
        note << "x = " << x << ", y = " << y << "  -> (" << px << ", " << py << ")";
        PixelStep s = { px, py, error, note.str() };
        steps.push_back(s);
    }
    return steps;
}

