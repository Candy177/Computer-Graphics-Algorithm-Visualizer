#ifndef SCENE_H
#define SCENE_H

// Person 4: magnified grid, pixels, markers, colours, mouse, zoom/pan.

#include <vector>
#include "MainEngine.h"   // PixelStep is defined there

struct Scene {
    // ---- filled by the engine (syncScene) ----
    std::vector<PixelStep> steps;
    int  current = -1;
    bool isCircle = false;
    int  x1 = 0, y1 = 0, x2 = 0, y2 = 0;

    // ---- mouse selection ----
    bool hasStart = false;
    bool hasEnd = false;
    int  startX = 0, startY = 0;   // kept apart: syncScene overwrites x1,y1

    // ---- view ----
    float zoom = 1.0f;
    float panX = 0.0f, panY = 0.0f;   // in screen pixels
    float pointerAngle = 0.0f;        // degrees
};

// width/height = size of the drawing area (the current viewport)
void sceneDraw(const Scene& s, int width, int height);
void sceneTick(Scene& s);
void sceneKey(Scene& s, unsigned char key);

// x,y = mouse position measured from the TOP-LEFT of the drawing area.
// Returns true when the second point has been chosen.
bool sceneMouse(Scene& s, int button, int state, int x, int y,
                int width, int height);

#endif

