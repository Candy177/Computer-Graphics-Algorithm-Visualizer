 #include "Scene.h"
#include <GL/freeglut.h>
#include <cmath>

static const float CELL = 20.0f;  // حجم المربع بالبكسل
static const int HALF = 30;       // الشبكة من -30 لـ 30

static void quad(float x, float y, float h) {
    glBegin(GL_QUADS);
    glVertex2f(x - h, y - h); glVertex2f(x + h, y - h);
    glVertex2f(x + h, y + h); glVertex2f(x - h, y + h);
    glEnd();
}

static void drawGrid() {
    glBegin(GL_LINES);
    glColor3f(0.85f, 0.85f, 0.85f);
    for (int i = -HALF; i <= HALF + 1; i++) {
        float v = i - 0.5f;
        glVertex2f(v, -HALF - 0.5f); glVertex2f(v, HALF + 0.5f);
        glVertex2f(-HALF - 0.5f, v); glVertex2f(HALF + 0.5f, v);
    }
    glColor3f(0.2f, 0.2f, 0.2f);  // المحاور
    glVertex2f(-HALF, 0); glVertex2f(HALF, 0);
    glVertex2f(0, -HALF); glVertex2f(0, HALF);
    glEnd();
}

static void drawSymmetry(const Scene& s, const PixelStep& p) {
    int dx = p.x - s.x1, dy = p.y - s.y1;
    int pts[8][2] = { {dx, dy}, {-dx, dy}, {dx, -dy}, {-dx, -dy},
                      {dy, dx}, {-dy, dx}, {dy, -dx}, {-dy, -dx} };
    glColor3f(0.55f, 0.8f, 1.0f);
    for (int i = 0; i < 8; i++)
        quad((float)(s.x1 + pts[i][0]), (float)(s.y1 + pts[i][1]), 0.45f);
}

static void drawPixels(const Scene& s) {
    int last = s.current;
    if (last >= (int)s.steps.size()) last = (int)s.steps.size() - 1;
    if (last < 0) return;

    // steps بتاعة الدايرة إحداثيات مطلقة للـ octant الأول
    if (s.isCircle)
        for (int i = 0; i <= last; i++) drawSymmetry(s, s.steps[i]);

    for (int i = 0; i <= last; i++) {
        if (i == last) glColor3f(0.9f, 0.1f, 0.1f);
        else           glColor3f(0.1f, 0.7f, 0.2f);
        quad((float)s.steps[i].x, (float)s.steps[i].y, 0.45f);
    }

    float x = (float)s.steps[last].x, y = (float)s.steps[last].y;
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x - 0.5f, y - 0.5f); glVertex2f(x + 0.5f, y - 0.5f);
    glVertex2f(x + 0.5f, y + 0.5f); glVertex2f(x - 0.5f, y + 0.5f);
    glEnd();

    glPushMatrix();  // مؤشر الخطوة
    glTranslatef(x, y + 1.6f, 0);
    glRotatef(s.markerAngle, 0, 0, 1);
    glColor3f(1.0f, 0.6f, 0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2f(0, -0.8f); glVertex2f(-0.7f, 0.5f); glVertex2f(0.7f, 0.5f);
    glEnd();
    glPopMatrix();
}

static void drawIdeal(const Scene& s) {
    if (!s.hasStart || !s.hasEnd) return;
    glColor3f(0.5f, 0.5f, 0.5f);
    if (s.isCircle) {
        float r = std::sqrt((float)((s.x2 - s.x1) * (s.x2 - s.x1) +
                                    (s.y2 - s.y1) * (s.y2 - s.y1)));
        r = std::floor(r + 0.5f);
        glBegin(GL_LINE_LOOP);
        for (int i = 0; i < 100; i++) {
            float a = i * 6.2831853f / 100;
            glVertex2f(s.x1 + r * std::cos(a), s.y1 + r * std::sin(a));
        }
    } else {
        glBegin(GL_LINES);
        glVertex2i(s.x1, s.y1); glVertex2i(s.x2, s.y2);
    }
    glEnd();
}

static void drawLegend(int height) {
    const char* names[] = { "Ideal", "Chosen", "Current", "Symmetry" };
    const float colors[4][3] = { {0.5f, 0.5f, 0.5f}, {0.1f, 0.7f, 0.2f},
                                 {0.9f, 0.1f, 0.1f}, {0.55f, 0.8f, 1.0f} };
    for (int i = 0; i < 4; i++) {
        float y = height - 20.0f - i * 20.0f;
        glColor3fv(colors[i]);
        quad(20, y, 7);
        glColor3f(0, 0, 0);
        glRasterPos2f(35, y - 5);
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

    glPushMatrix();
    glTranslatef(width / 2.0f + s.panX, height / 2.0f + s.panY, 0);
    glScalef(CELL * s.zoom, CELL * s.zoom, 1);
    drawGrid();
    drawPixels(s);
    drawIdeal(s);

    glPointSize(8);
    glColor3f(0.5f, 0.0f, 0.6f);
    glBegin(GL_POINTS);
    if (s.hasStart) glVertex2i(s.x1, s.y1);
    if (s.hasEnd)   glVertex2i(s.x2, s.y2);
    glEnd();
    glPopMatrix();

    drawLegend(height);
}

bool sceneMouse(Scene& s, int button, int state, int x, int y,
                int width, int height) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return false;
    y = height - y;
    // عكس الـ translate والـ scale
    float wx = (x - width / 2.0f - s.panX) / (CELL * s.zoom);
    float wy = (y - height / 2.0f - s.panY) / (CELL * s.zoom);
    int gx = (int)std::floor(wx + 0.5f), gy = (int)std::floor(wy + 0.5f);
    if (gx < -HALF || gx > HALF || gy < -HALF || gy > HALF) return false;

    if (!s.hasStart || s.hasEnd) {  // كليك أول
        s.x1 = gx; s.y1 = gy;
        s.hasStart = true; s.hasEnd = false;
        s.steps.clear(); s.current = -1;
        return false;
    }
    s.x2 = gx; s.y2 = gy;           // كليك تاني
    s.hasEnd = true;
    return true;
}

bool sceneKey(Scene& s, unsigned char key) {
    switch (key) {
        case 'z': case 'Z': if (s.zoom < 4.0f)  s.zoom *= 1.2f; break;
        case 'x': case 'X': if (s.zoom > 0.3f)  s.zoom /= 1.2f; break;
        case 'i': case 'I': s.panY -= 20; break;
        case 'k': case 'K': s.panY += 20; break;
        case 'j': case 'J': s.panX += 20; break;
        case 'l': case 'L': s.panX -= 20; break;
        default: return false;
    }
    return true;
}

void sceneTick(Scene& s) {
    s.markerAngle = std::fmod(s.markerAngle + 5.0f, 360.0f);
}

