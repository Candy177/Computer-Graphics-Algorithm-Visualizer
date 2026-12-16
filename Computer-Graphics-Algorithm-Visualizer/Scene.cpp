
#include "Scene.h"
#include <GL/freeglut.h>
#include <cmath>
#include <algorithm>

static const float CELL = 20.0f;
static const int HALF = 30;

static void quad(float x, float y, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x-h, y-h);
    glVertex2f(x+h, y-h);
    glVertex2f(x+h, y+h);
    glVertex2f(x-h, y+h);
    glEnd();
}

static void drawGrid() {
    glBegin(GL_LINES);

    glColor3f(0.85f, 0.85f, 0.85f);

    for (int i = -HALF; i <= HALF+1; i++) {
        float v = i - 0.5f;
        glVertex2f(v, -HALF-0.5f);
        glVertex2f(v, HALF+0.5f);
        glVertex2f(-HALF-0.5f, v);
        glVertex2f(HALF+0.5f, v);
    }

    glColor3f(0.2f, 0.2f, 0.2f);
    glVertex2f(-HALF, 0);
    glVertex2f(HALF, 0);
    glVertex2f(0, -HALF);
    glVertex2f(0, HALF);

    glEnd();
}

static void drawSymmetry(const Scene& s, const PixelStep& p) {
    int dx = p.x - s.x1;
    int dy = p.y - s.y1;

    int pts[8][2] = {
        {dx,dy}, {-dx,dy},
        {dx,-dy}, {-dx,-dy},
        {dy,dx}, {-dy,dx},
        {dy,-dx}, {-dy,-dx}
    };

    glColor3f(0.55f, 0.8f, 1.0f);

    for (int i = 0; i < 8; i++)
        quad(s.x1 + pts[i][0], s.y1 + pts[i][1], 0.45f);
}

static void drawPixels(const Scene& s) {
    int last = std::min(s.current, (int)s.steps.size()-1);

    if (last < 0) return;

    if (s.isCircle) {
        for (int i = 0; i <= last; i++)
            drawSymmetry(s, s.steps[i]);
    }

    // All selected pixels are green (no red).
    glColor3f(0.1f, 0.7f, 0.2f);

    for (int i = 0; i <= last; i++)
        quad(s.steps[i].x, s.steps[i].y, 0.45f);

    // Current step indicator.
    float x = (float)s.steps[last].x;
    float y = (float)s.steps[last].y;

    glPushMatrix();

    glTranslatef(x, y + 1.6f, 0);
    glRotatef(s.markerAngle, 0, 0, 1);

    glColor3f(1.0f, 0.6f, 0.0f);

    glBegin(GL_TRIANGLES);
    glVertex2f(0, -0.8f);
    glVertex2f(-0.7f, 0.5f);
    glVertex2f(0.7f, 0.5f);
    glEnd();

    glPopMatrix();
}

static void drawIdeal(const Scene& s) {
    if (!s.hasStart || !s.hasEnd) return;

    glColor3f(0.5f, 0.5f, 0.5f);

    if (s.isCircle) {
        float dx = (float)(s.x2-s.x1);
        float dy = (float)(s.y2-s.y1);

        float r = std::floor(std::sqrt(dx*dx + dy*dy) + 0.5f);

        glBegin(GL_LINE_LOOP);

        for (int i = 0; i < 100; i++) {
            float a = i * 6.2831853f / 100;
            glVertex2f(
                s.x1 + r*std::cos(a),
                s.y1 + r*std::sin(a)
            );
        }
    }
    else {
        glBegin(GL_LINES);
        glVertex2i(s.x1, s.y1);
        glVertex2i(s.x2, s.y2);
    }

    glEnd();
}

static void drawLegend(int height) {
    const char* names[] = {
        "Ideal", "Chosen", "Symmetry"
    };

    const float colors[3][3] = {
        {0.5f,0.5f,0.5f},
        {0.1f,0.7f,0.2f},
        {0.55f,0.8f,1.0f}
    };

    for (int i = 0; i < 3; i++) {
        float y = height - 30.0f - i*22.0f;

        glColor3fv(colors[i]);
        quad(25, y, 6);

        glColor3f(1,1,1);
        glRasterPos2f(40, y-5);

        for (const char* c = names[i]; *c; c++)
            glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
}

void sceneDraw(const Scene& s, int width, int height) {

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Automatic zoom to keep the complete grid visible.
    float fitX = (float)width / (2.0f * (HALF + 2) * CELL);
    float fitY = (float)height / (2.0f * (HALF + 2) * CELL);

    float autoZoom = std::min(1.0f, std::min(fitX, fitY));
    float finalZoom = autoZoom * s.zoom;

    glPushMatrix();

    glTranslatef(
        width/2.0f + s.panX,
        height/2.0f + s.panY,
        0
    );

    glScalef(CELL*finalZoom, CELL*finalZoom, 1);

    drawGrid();
    drawIdeal(s);
    drawPixels(s);

    glPointSize(8);
    glColor3f(0.5f,0.0f,0.6f);

    glBegin(GL_POINTS);
    if (s.hasStart) glVertex2i(s.x1,s.y1);
    if (s.hasEnd) glVertex2i(s.x2,s.y2);
    glEnd();

    glPopMatrix();

    drawLegend(height);
}

bool sceneMouse(Scene& s, int button, int state, int x, int y,
                int width, int height) {

    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return false;

    y = height-y;

    float fitX = (float)width / (2.0f*(HALF+2)*CELL);
    float fitY = (float)height / (2.0f*(HALF+2)*CELL);
    float finalZoom = std::min(1.0f,std::min(fitX,fitY))*s.zoom;

    float wx = (x-width/2.0f-s.panX)/(CELL*finalZoom);
    float wy = (y-height/2.0f-s.panY)/(CELL*finalZoom);

    int gx = (int)std::floor(wx+0.5f);
    int gy = (int)std::floor(wy+0.5f);

    if (gx < -HALF || gx > HALF || gy < -HALF || gy > HALF)
        return false;

    if (!s.hasStart || s.hasEnd) {
        s.x1 = gx;
        s.y1 = gy;
        s.hasStart = true;
        s.hasEnd = false;
        s.steps.clear();
        s.current = -1;
        return false;
    }

    s.x2 = gx;
    s.y2 = gy;
    s.hasEnd = true;

    return true;
}


bool sceneKey(Scene& s, unsigned char key) {
    switch(key) {

        // Zoom In
        case 'z':
        case 'Z':
            s.zoom *= 1.3f;
            if (s.zoom > 5.0f)
                s.zoom = 5.0f;
            break;

        // Zoom Out
        case 'x':
        case 'X':
            s.zoom /= 1.3f;
            if (s.zoom < 0.3f)
                s.zoom = 0.3f;
            break;

        // Move grid
        case 'i':
        case 'I':
            s.panY -= 20;
            break;

        case 'k':
        case 'K':
            s.panY += 20;
            break;

        case 'j':
        case 'J':
            s.panX += 20;
            break;

        case 'l':
        case 'L':
            s.panX -= 20;
            break;

        default:
            return false;
    }

    return true;
}

void sceneTick(Scene& s) {
    s.markerAngle = std::fmod(s.markerAngle+5.0f,360.0f);
}
