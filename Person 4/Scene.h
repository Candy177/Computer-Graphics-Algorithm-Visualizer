#ifndef SCENE_H
#define SCENE_H

#include "Lines.h"

struct Scene {
    std::vector<PixelStep> steps;  
    int current = -1;               
    bool isCircle = false;
    bool hasStart = false, hasEnd = false;
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;  
    float zoom = 1.0f, panX = 0.0f, panY = 0.0f;
    float markerAngle = 0.0f;
};

void sceneDraw(const Scene& s, int width, int height);   // من غير glClear ولا swap
bool sceneMouse(Scene& s, int button, int state, int x, int y,
                int width, int height);                  // true لما النقطتين يكملوا
bool sceneKey(Scene& s, unsigned char key);           
void sceneTick(Scene& s);                                

#endif

