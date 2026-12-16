// Side test (NOT part of the project): prints the points in the console.
#include <cstdio>
#include "Lines.h"
#include "Matrix3.h"

static void show(const char* name, const std::vector<PixelStep>& v)
{
    printf("%s : %d pixels\n", name, (int)v.size());
    for (size_t i = 0; i < v.size(); i++)
        printf("  (%d,%d) p=%.1f  %s\n", v[i].x, v[i].y, v[i].param, v[i].note.c_str());
}

int main()
{
    show("Bresenham (0,0)->(10,4)", bresenhamLine(0, 0, 10, 4));
    printf("size checks: %d %d %d %d\n",
        (int)bresenhamLine(0,0,4,10).size(),
        (int)bresenhamLine(0,10,10,0).size(),
        (int)bresenhamLine(10,4,0,0).size(),
        (int)bresenhamLine(5,5,5,5).size());
    show("DDA (0,0)->(10,4)", ddaLine(0, 0, 10, 4));

    int a = 0, b = 0, c = 10, d = 0;
    rotateLinePoints(a, b, c, d, 90);
    printf("rotate (0,0)-(10,0) by 90 deg around centre: (%d,%d)-(%d,%d)\n", a, b, c, d);
    return 0;
}
