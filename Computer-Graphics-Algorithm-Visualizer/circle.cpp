
#include "Circle.h"
#include <cmath>

// Midpoint Circle Algorithm
std::vector<PixelStep> midpointCircle(int cx, int cy, int r)
{
    std::vector<PixelStep> steps;

    // Check radius
    if (r < 1)
        return steps;

    // Initial values
    int x = 0;
    int y = r;

    // Initial Decision Parameter
    int p = 1 - r;

    // Store the starting point
    steps.push_back({
        x, y, static_cast<float>(p), "Start"
    });

    // Midpoint Circle iterations
    while (x < y)
    {
        if (p < 0)
        {
            // Choose East
            x++;
            p = p + 2 * x + 1;
        }
        else
        {
            // Choose South-East
            x++;
            y--;
            p = p + 2 * (x - y) + 1;
        }

        // Store only valid first-octant points
        if (x <= y)
        {
            steps.push_back({
                x, y, static_cast<float>(p), "Next Point"
            });
        }
    }

    return steps;
}

// Generate the 8 symmetric points
std::vector<std::pair<int, int>> plotCirclePoints(
    int cx, int cy, int x, int y)
{
    std::vector<std::pair<int, int>> points;

    points.push_back({cx + x, cy + y});
    points.push_back({cx - x, cy + y});
    points.push_back({cx + x, cy - y});
    points.push_back({cx - x, cy - y});

    points.push_back({cx + y, cy + x});
    points.push_back({cx - y, cy + x});
    points.push_back({cx + y, cy - x});
    points.push_back({cx - y, cy - x});

    return points;
}
