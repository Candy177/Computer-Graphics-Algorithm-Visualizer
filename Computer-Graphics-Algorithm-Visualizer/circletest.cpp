

#include "Circle.h"
#include <iostream>

using namespace std;

int main()
{
    int cx = 10;
    int cy = 10;
    int r = 8;

    // Test Midpoint Circle
    vector<PixelStep> steps = midpointCircle(cx, cy, r);

    cout << "Midpoint Circle Results\n";
    cout << "-----------------------\n";

    for (int i = 0; i < steps.size(); i++)
    {
        cout << "Step: " << i
             << " | X: " << steps[i].x
             << " | Y: " << steps[i].y
             << " | P: " << steps[i].param
             << " | Note: " << steps[i].note
             << endl;
    }

    // Test Circle Symmetry
    cout << "\nCircle Symmetry Results\n";
    cout << "-----------------------\n";

    if (!steps.empty())
    {
        vector<pair<int, int>> points =
            plotCirclePoints(cx, cy, steps[0].x, steps[0].y);

        for (int i = 0; i < points.size(); i++)
        {
            cout << "Point " << i + 1
                 << ": ("
                 << points[i].first << ", "
                 << points[i].second << ")"
                 << endl;
        }
    }
    // Test another point
    cout << "\nSymmetry for another point\n";

    if (steps.size() > 1)
    {
        vector<pair<int, int>> points =
            plotCirclePoints(cx, cy, steps[1].x, steps[1].y);

        for (int i = 0; i < points.size(); i++)
        {
            cout << "Point " << i + 1 << ": ("
                 << points[i].first << ", "
                 << points[i].second << ")"
                 << endl;
        }
    }

    return 0;
}
