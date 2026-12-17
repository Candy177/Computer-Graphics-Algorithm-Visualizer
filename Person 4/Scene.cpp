#include "Scene.h"
#include <GL/freeglut.h>
#include <cmath>

// Grid layout: one grid unit = one "pixel" square centred on integer (x, y).
static const float CELL = 18.0f;                 // screen pixels at zoom 1
static const float ORIGIN_X = 50.0f;             // screen position of (0,0)
static const float ORIGIN_Y = 40.0f;
static const int   MIN_X = -30, MAX_X = 60;
static const int   MIN_Y = -30, MAX_Y = 45;
static const float PI = 3.14159265f;

// ------------------------------------------------------------------
// Small drawing helpers (all in grid units)
// ------------------------------------------------------------------
static void drawCell(int x, int y)
{
    glBegin(GL_QUADS);
    glVertex2f(x - 0.5f, y - 0.5f);
    glVertex2f(x + 0.5f, y - 0.5f);
    glVertex2f(x + 0.5f, y + 0.5f);
    glVertex2f(x - 0.5f, y + 0.5f);
    glEnd();
}

static void drawDot(int x, int y, float r)       // octagon marker
{
    glBegin(GL_POLYGON);
    for (int i = 0; i < 8; i++)
    {
        float a = i * PI / 4.0f;
        glVertex2f(x + r * std::cos(a), y + r * std::sin(a));
    }
    glEnd();
}

static void drawLabel(float x, float y, const char* text)
{
    glRasterPos2f(x, y);
    for (const char* c = text; *c; ++c)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
}

// ------------------------------------------------------------------
// Scene parts
// ------------------------------------------------------------------
static void drawGrid()
{
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(0.22f, 0.25f, 0.31f);
    for (int x = MIN_X; x <= MAX_X + 1; x++)
    {
        glVertex2f(x - 0.5f, MIN_Y - 0.5f);
        glVertex2f(x - 0.5f, MAX_Y + 0.5f);
    }
    for (int y = MIN_Y; y <= MAX_Y + 1; y++)
    {
        glVertex2f(MIN_X - 0.5f, y - 0.5f);
        glVertex2f(MAX_X + 0.5f, y - 0.5f);
    }
    // axes
    glColor3f(0.55f, 0.60f, 0.70f);
    glVertex2f(MIN_X, 0);  glVertex2f(MAX_X, 0);
    glVertex2f(0, MIN_Y);  glVertex2f(0, MAX_Y);
    glEnd();
}

static void drawPixels(const Scene& s)
{
    if (s.current < 0 || s.current >= (int)s.steps.size())
        return;

    // circle: the 7 mirrored copies of every computed point
    if (s.isCircle)
    {
        glColor3f(0.35f, 0.70f, 1.0f);
        for (int i = 0; i <= s.current; i++)
        {
            int a = s.steps[i].x - s.x1;
            int b = s.steps[i].y - s.y1;
            drawCell(s.x1 + a, s.y1 + b);
            drawCell(s.x1 - a, s.y1 + b);
            drawCell(s.x1 + a, s.y1 - b);
            drawCell(s.x1 - a, s.y1 - b);
            drawCell(s.x1 + b, s.y1 + a);
            drawCell(s.x1 - b, s.y1 + a);
            drawCell(s.x1 + b, s.y1 - a);
            drawCell(s.x1 - b, s.y1 - a);
        }
    }

    // pixels chosen by the algorithm so far
    glColor3f(0.20f, 0.75f, 0.35f);
    for (int i = 0; i < s.current; i++)
        drawCell(s.steps[i].x, s.steps[i].y);

    // current pixel
    const PixelStep& cur = s.steps[s.current];
    glColor3f(0.90f, 0.22f, 0.22f);
    drawCell(cur.x, cur.y);

    glColor3f(1.0f, 1.0f, 1.0f);
    glLineWidth(2.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(cur.x - 0.5f, cur.y - 0.5f);
    glVertex2f(cur.x + 0.5f, cur.y - 0.5f);
    glVertex2f(cur.x + 0.5f, cur.y + 0.5f);
    glVertex2f(cur.x - 0.5f, cur.y + 0.5f);
    glEnd();
    glLineWidth(1.0f);
}

static void drawIdealShape(const Scene& s)
{
    glColor3f(0.75f, 0.75f, 0.75f);
    glLineWidth(2.0f);
    if (s.isCircle)
    {
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 120; i++)
        {
            float a = i * 2.0f * PI / 120.0f;
            glVertex2f(s.x1 + g_radius * std::cos(a),
                       s.y1 + g_radius * std::sin(a));
        }
        glEnd();
    }
    else
    {
        glBegin(GL_LINES);
        glVertex2i(s.x1, s.y1);
        glVertex2i(s.x2, s.y2);
        glEnd();
    }
    glLineWidth(1.0f);
}

// Rotating triangle that orbits the current pixel
static void drawPointer(const Scene& s)
{
    if (s.current < 0 || s.current >= (int)s.steps.size())
        return;

    glPushMatrix();
    glTranslatef((float)s.steps[s.current].x, (float)s.steps[s.current].y, 0.0f);
    glRotatef(s.pointerAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(1.0f, 0.85f, 0.25f);
    glBegin(GL_TRIANGLES);
    glVertex2f( 0.0f, 0.75f);
    glVertex2f(-0.4f, 1.45f);
    glVertex2f( 0.4f, 1.45f);
    glEnd();
    glPopMatrix();
}

static void drawLegend(const Scene& s, int width, int height)
{
    int count = s.isCircle ? 4 : 3;
    const float w = 170.0f, h = count * 22.0f + 12.0f;
    float x0 = width - w - 10.0f;
    float y0 = height - h - 10.0f;

    glColor3f(0.05f, 0.06f, 0.09f);
    glBegin(GL_QUADS);
    glVertex2f(x0, y0);
    glVertex2f(x0 + w, y0);
    glVertex2f(x0 + w, y0 + h);
    glVertex2f(x0, y0 + h);
    glEnd();

    const float colors[4][3] = {
        {0.75f, 0.75f, 0.75f}, {0.20f, 0.75f, 0.35f},
        {0.90f, 0.22f, 0.22f}, {0.35f, 0.70f, 1.0f}
    };
    const char* names[4] = {
        s.isCircle ? "Ideal circle" : "Ideal line",
        "Chosen pixel", "Current pixel", "Symmetric points"
    };

    for (int i = 0; i < count; i++)
    {
        float y = y0 + h - 22.0f - i * 22.0f;
        glColor3fv(colors[i]);
        glBegin(GL_QUADS);
        glVertex2f(x0 + 10, y);
        glVertex2f(x0 + 22, y);
        glVertex2f(x0 + 22, y + 12);
        glVertex2f(x0 + 10, y + 12);
        glEnd();
        glColor3f(1.0f, 1.0f, 1.0f);
        drawLabel(x0 + 30, y + 2, names[i]);
    }
}

// ------------------------------------------------------------------
// Public functions
// ------------------------------------------------------------------
void sceneDraw(const Scene& s, int width, int height)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, width, 0, height);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    bool waiting = s.hasStart && !s.hasEnd;   // only one point chosen

    glPushMatrix();
    glTranslatef(ORIGIN_X + s.panX, ORIGIN_Y + s.panY, 0.0f);
    glScalef(CELL * s.zoom, CELL * s.zoom, 1.0f);

    drawGrid();

    if (waiting)
    {
        glColor3f(1.0f, 0.85f, 0.25f);
        drawDot(s.startX, s.startY, 0.4f);
    }
    else
    {
        drawPixels(s);
        drawIdealShape(s);

        glColor3f(1.0f, 0.85f, 0.25f);
        drawDot(s.x1, s.y1, 0.25f);           // start point / centre
        if (!s.isCircle)
            drawDot(s.x2, s.y2, 0.25f);       // end point

        drawPointer(s);
    }

    glPopMatrix();

    drawLegend(s, width, height);
}

void sceneTick(Scene& s)
{
    s.pointerAngle += 15.0f;
    if (s.pointerAngle >= 360.0f)
        s.pointerAngle -= 360.0f;
}

void sceneKey(Scene& s, unsigned char key)
{
    const float PAN = 20.0f;
    switch (key)
    {
        case 'z': s.zoom *= 1.2f; break;
        case 'x': s.zoom /= 1.2f; break;
        case 'i': s.panY += PAN;  break;   // up
        case 'k': s.panY -= PAN;  break;   // down
        case 'j': s.panX += PAN;  break;   // right
        case 'l': s.panX -= PAN;  break;   // left
    }
    if (s.zoom < 0.4f) s.zoom = 0.4f;
    if (s.zoom > 4.0f) s.zoom = 4.0f;
}

bool sceneMouse(Scene& s, int button, int state, int x, int y,
                int width, int height)
{
    (void)width;
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return false;

    // flip Y, then undo the translate and the scale used in sceneDraw
    float sx = (float)x;
    float sy = (float)(height - y);
    int gx = (int)std::floor((sx - ORIGIN_X - s.panX) / (CELL * s.zoom) + 0.5f);
    int gy = (int)std::floor((sy - ORIGIN_Y - s.panY) / (CELL * s.zoom) + 0.5f);

    if (gx < MIN_X || gx > MAX_X || gy < MIN_Y || gy > MAX_Y)
        return false;

    if (!s.hasStart || s.hasEnd)     // first click of a new shape
    {
        s.startX = gx;
        s.startY = gy;
        s.hasStart = true;
        s.hasEnd = false;
        return false;
    }

    // second click: publish both points for the engine
    s.x1 = s.startX;
    s.y1 = s.startY;
    s.x2 = gx;
    s.y2 = gy;
    s.hasEnd = true;
    return true;
}

