
#include "MainEngine.h"
#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

#ifdef HAVE_LINES
#include "Lines.h"
#include "Matrix3.h"
#endif

#ifdef HAVE_CIRCLE
#include "Circle.h"
#endif

#ifdef HAVE_TEXTUI
#include "TextUI.h"
#endif

#ifdef HAVE_SCENE
#include "Scene.h"
static Scene g_scene;
#endif

// ============================================================
// Screen Layout
// ============================================================

static const int UI_PANEL_HEIGHT = 260;

// ============================================================
// Shared State
// ============================================================

bool g_isRunning = true;
int g_currentStep = 0;
int g_timerDelayMs = 180;

int g_windowWidth = 900;
int g_windowHeight = 650;

AlgorithmType g_activeAlgorithm = AlgorithmType::BRESENHAM;

std::vector<PixelStep> g_steps;

bool g_showHelp = false;

int g_x1 = 1, g_y1 = 1;
int g_x2 = 12, g_y2 = 7;

int g_cx = 10, g_cy = 10;
int g_radius = 8;

// ============================================================
// Placeholder Steps
// ============================================================

static std::vector<PixelStep> placeholderSteps()
{
    std::vector<PixelStep> steps;

    steps.push_back({1, 1, 0.0f, "Start"});
    steps.push_back({2, 1, 2.0f, "Move East"});
    steps.push_back({3, 2, -2.0f, "Move North-East"});
    steps.push_back({4, 2, 0.0f, "Move East"});
    steps.push_back({5, 3, -4.0f, "Move North-East"});
    steps.push_back({6, 3, -2.0f, "End"});

    return steps;
}

// ============================================================
// Text Helper
// ============================================================

static void drawText(
    float x,
    float y,
    const char* text,
    void* font = GLUT_BITMAP_9_BY_15)
{
    glRasterPos2f(x, y);

    for (const char* c = text; *c; ++c)
        glutBitmapCharacter(font, *c);
}

// ============================================================
// Scene Synchronization
// ============================================================

#ifdef HAVE_SCENE

static void syncScene()
{
    g_scene.steps = g_steps;
    g_scene.current = g_currentStep;

    g_scene.isCircle =
        (g_activeAlgorithm == AlgorithmType::MIDPOINT_CIRCLE);

    if (g_scene.isCircle)
    {
        g_scene.x1 = g_cx;
        g_scene.y1 = g_cy;
    }
    else
    {
        g_scene.x1 = g_x1;
        g_scene.y1 = g_y1;
        g_scene.x2 = g_x2;
        g_scene.y2 = g_y2;
    }
}

#endif

// ============================================================
// State Management
// ============================================================

void initEngineState(
    const std::vector<PixelStep>& steps,
    int delayMs)
{
    g_steps = steps;
    g_currentStep = g_steps.empty() ? -1 : 0;

    g_timerDelayMs = (delayMs < 30) ? 30 : delayMs;
    g_isRunning = true;

#ifdef HAVE_SCENE
    syncScene();
#endif
}

void initEngine(int delayMs)
{
    initEngineState(std::vector<PixelStep>(), delayMs);
    recomputeSteps();
}

// ============================================================
// Algorithm Name
// ============================================================

const char* algorithmName(AlgorithmType algo)
{
    switch (algo)
    {
        case AlgorithmType::BRESENHAM:
            return "Bresenham Line";

        case AlgorithmType::DDA:
            return "DDA Line";

        case AlgorithmType::MIDPOINT_CIRCLE:
            return "Midpoint Circle";
    }

    return "Unknown";
}

// ============================================================
// Recompute Algorithm Steps
// ============================================================

void recomputeSteps()
{
    switch (g_activeAlgorithm)
    {
        case AlgorithmType::BRESENHAM:

#ifdef HAVE_LINES
            g_steps = bresenhamLine(
                g_x1, g_y1,
                g_x2, g_y2
            );
#else
            g_steps = placeholderSteps();
#endif
            break;

        case AlgorithmType::DDA:

#ifdef HAVE_LINES
            g_steps = ddaLine(
                g_x1, g_y1,
                g_x2, g_y2
            );
#else
            g_steps = placeholderSteps();
#endif
            break;

        case AlgorithmType::MIDPOINT_CIRCLE:

#ifdef HAVE_CIRCLE
            g_steps = midpointCircle(
                g_cx,
                g_cy,
                g_radius
            );
#else
            g_steps = placeholderSteps();
#endif
            break;
    }

    g_currentStep = g_steps.empty() ? -1 : 0;
    g_isRunning = true;

#ifdef HAVE_SCENE
    syncScene();
#endif

    glutPostRedisplay();
}

// ============================================================
// Input Parameters
// ============================================================

void setLinePoints(
    int x1, int y1,
    int x2, int y2)
{
    g_x1 = x1;
    g_y1 = y1;
    g_x2 = x2;
    g_y2 = y2;

    if (g_activeAlgorithm != AlgorithmType::MIDPOINT_CIRCLE)
        recomputeSteps();
}

void setCircleParams(int cx, int cy, int r)
{
    g_cx = cx;
    g_cy = cy;
    g_radius = (r < 1) ? 1 : r;

    if (g_activeAlgorithm == AlgorithmType::MIDPOINT_CIRCLE)
        recomputeSteps();
}

// ============================================================
// Algorithm Selection
// ============================================================

void setAlgorithm(AlgorithmType algo)
{
    g_activeAlgorithm = algo;

#ifdef HAVE_SCENE
    g_scene.hasStart = false;
    g_scene.hasEnd = false;
#endif

    recomputeSteps();
}

// ============================================================
// Animation Controls
// ============================================================

void togglePause()
{
    g_isRunning = !g_isRunning;
    glutPostRedisplay();
}

void resetSteps()
{
    g_currentStep = g_steps.empty() ? -1 : 0;
    g_isRunning = false;

#ifdef HAVE_SCENE
    syncScene();
#endif

    glutPostRedisplay();
}

void stepForward()
{
    if (g_steps.empty())
        return;

    g_isRunning = false;

    if (g_currentStep < (int)g_steps.size() - 1)
        g_currentStep++;

#ifdef HAVE_SCENE
    syncScene();
#endif

    glutPostRedisplay();
}

void stepBackward()
{
    if (g_steps.empty())
        return;

    g_isRunning = false;

    if (g_currentStep > 0)
        g_currentStep--;

#ifdef HAVE_SCENE
    syncScene();
#endif

    glutPostRedisplay();
}

void adjustSpeed(int deltaMs)
{
    g_timerDelayMs += deltaMs;

    if (g_timerDelayMs < 30)
        g_timerDelayMs = 30;

    if (g_timerDelayMs > 1000)
        g_timerDelayMs = 1000;
}

void toggleHelp()
{
    g_showHelp = !g_showHelp;
    glutPostRedisplay();
}

// ============================================================
// Help Overlay
// ============================================================

static void drawHelpOverlay()
{
    const float w = 460.0f;
    const float h = 300.0f;

    float x0 = 20.0f;
    float y0 = g_windowHeight - 20.0f - h;

    if (y0 < 0)
        y0 = 0;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0, 0, 0, 0.90f);

    glBegin(GL_QUADS);
    glVertex2f(x0, y0);
    glVertex2f(x0 + w, y0);
    glVertex2f(x0 + w, y0 + h);
    glVertex2f(x0, y0 + h);
    glEnd();

    glDisable(GL_BLEND);

    glColor3f(1.0f, 0.85f, 0.25f);

    float ty = y0 + h - 25;

    drawText(x0 + 15, ty, "CONTROLS (F1 = close)");

    static const char* lines[] =
    {
        "Space / P       Pause / Resume",
        "R               Reset",
        "1 / 2 / 3       Bresenham / DDA / Circle",
        "Right / Left    Step forward / backward",
        "Up / Down       Faster / Slower",
        "Mouse L-click   Select points",
        "Z / X           Zoom in / out",
        "I / K           Move grid up / down",
        "J / L           Move grid right / left",
        "Esc             Exit"
    };

    glColor3f(1, 1, 1);

    for (int i = 0; i < 10; i++)
    {
        ty -= 24;
        drawText(x0 + 15, ty, lines[i]);
    }
}

// ============================================================
// Display Callback
// ============================================================

void displayCallback()
{
    glClearColor(0.10f, 0.12f, 0.16f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    int drawingHeight = g_windowHeight - UI_PANEL_HEIGHT;

    if (drawingHeight < 200)
        drawingHeight = 200;

#ifdef HAVE_SCENE

    glViewport(
        0, 0,
        g_windowWidth,
        drawingHeight
    );

    syncScene();

    Scene sceneView = g_scene;

    // Circle algorithm returns offsets from its centre.
    // Convert them to absolute scene coordinates for drawing.
    if (sceneView.isCircle)
    {
        for (size_t i = 0; i < sceneView.steps.size(); i++)
        {
            sceneView.steps[i].x += g_cx;
            sceneView.steps[i].y += g_cy;
        }
    }

    sceneDraw(
        sceneView,
        g_windowWidth,
        drawingHeight
    );

#else

    glViewport(
        0, 0,
        g_windowWidth,
        drawingHeight
    );

    if (!g_steps.empty() &&
        g_currentStep >= 0 &&
        g_currentStep < (int)g_steps.size())
    {
        const PixelStep& cur = g_steps[g_currentStep];

        float cell = 30.0f;
        float sx = 100.0f + cur.x * cell;
        float sy = 100.0f + cur.y * cell;

        glColor3f(0.2f, 0.8f, 0.5f);

        glBegin(GL_QUADS);
        glVertex2f(sx, sy);
        glVertex2f(sx + cell, sy);
        glVertex2f(sx + cell, sy + cell);
        glVertex2f(sx, sy + cell);
        glEnd();
    }

#endif

    // Restore full window for UI.
    glViewport(
        0, 0,
        g_windowWidth,
        g_windowHeight
    );

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(
        0,
        g_windowWidth,
        0,
        g_windowHeight
    );

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

#ifdef HAVE_TEXTUI
    textUIDraw();
#endif

    if (g_showHelp)
    {
        drawHelpOverlay();
    }
    else
    {
        glColor3f(0.65f, 0.70f, 0.75f);

        drawText(
            10, 10,
            "F1: Help",
            GLUT_BITMAP_HELVETICA_12
        );
    }

    glutSwapBuffers();
}

// ============================================================
// Window Resize
// ============================================================

void reshapeCallback(int w, int h)
{
    if (h == 0)
        h = 1;

    g_windowWidth = w;
    g_windowHeight = h;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(0, w, 0, h);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// ============================================================
// Animation Timer
// ============================================================

void stepTimerCallback(int value)
{
    (void)value;

    if (g_isRunning && !g_steps.empty())
    {
        if (g_currentStep < (int)g_steps.size() - 1)
            g_currentStep++;
        else
            g_isRunning = false;

#ifdef HAVE_SCENE
        syncScene();
#endif

        glutPostRedisplay();
    }

#ifdef HAVE_SCENE
    sceneTick(g_scene);
    glutPostRedisplay();
#endif

    glutTimerFunc(
        g_timerDelayMs,
        stepTimerCallback,
        0
    );
}

// ============================================================
// Keyboard Callback
// ============================================================

void keyboardCallback(unsigned char key, int x, int y)
{
    (void)x;
    (void)y;

    // Convert uppercase letters to lowercase
    if (key >= 'A' && key <= 'Z')
        key = key - 'A' + 'a';

    switch (key)
    {
        case ' ':
        case 'p':
            togglePause();
            break;

        case 'r':
            resetSteps();
            break;

        case '1':
            setAlgorithm(AlgorithmType::BRESENHAM);
            break;

        case '2':
            setAlgorithm(AlgorithmType::DDA);
            break;

        case '3':
            setAlgorithm(AlgorithmType::MIDPOINT_CIRCLE);
            break;
        case 'q':
        case 'e':
            if (g_activeAlgorithm != AlgorithmType::MIDPOINT_CIRCLE)
            {
                int x1 = g_x1, y1 = g_y1, x2 = g_x2, y2 = g_y2;
                rotateLinePoints(x1, y1, x2, y2, key == 'q' ? 15.0f : -15.0f);
                setLinePoints(x1, y1, x2, y2);
            }
            break;
        case 'z':
        case 'x':
        case 'i':
        case 'k':
        case 'j':
        case 'l':
#ifdef HAVE_SCENE
            sceneKey(g_scene, key);
            glutPostRedisplay();
#endif
            break;

        case 27:
            glutLeaveMainLoop();
            break;
    }

    glutPostRedisplay();
}


// ============================================================
// Special Keyboard Callback
// ============================================================

void specialCallback(int key, int x, int y)
{
    (void)x;
    (void)y;

    switch (key)
    {
        case GLUT_KEY_F1:
            toggleHelp();
            break;

        case GLUT_KEY_RIGHT:
            stepForward();
            break;

        case GLUT_KEY_LEFT:
            stepBackward();
            break;

        case GLUT_KEY_UP:
            adjustSpeed(-30);
            break;

        case GLUT_KEY_DOWN:
            adjustSpeed(30);
            break;

        default:
            break;
    }
}

// ============================================================
// Mouse Callback
// ============================================================

void mouseCallback(int button, int state, int x, int y)
{
    if (state != GLUT_DOWN)
        return;

#ifdef HAVE_SCENE

    int drawingHeight = g_windowHeight - UI_PANEL_HEIGHT;

    if (drawingHeight < 200)
        drawingHeight = 200;

    // Ignore clicks outside the drawing area.
    int drawingTop = g_windowHeight - drawingHeight;

    if (y < drawingTop)
        return;

    int localY = y - drawingTop;

    bool completed = sceneMouse(
        g_scene,
        button,
        state,
        x,
        localY,
        g_windowWidth,
        drawingHeight
    );

    if (completed)
    {
        if (g_activeAlgorithm == AlgorithmType::MIDPOINT_CIRCLE)
        {
            int dx = g_scene.x2 - g_scene.x1;
            int dy = g_scene.y2 - g_scene.y1;

            int radius = (int)std::floor(
                std::sqrt(
                    (float)(dx * dx + dy * dy)
                ) + 0.5f
            );

            setCircleParams(
                g_scene.x1,
                g_scene.y1,
                radius
            );
        }
        else
        {
            setLinePoints(
                g_scene.x1,
                g_scene.y1,
                g_scene.x2,
                g_scene.y2
            );
        }
    }
    else if (g_scene.hasStart && !g_scene.hasEnd)
    {
        g_steps.clear();
        g_currentStep = -1;
        g_isRunning = false;

#ifdef HAVE_SCENE
        syncScene();
#endif
    }

#endif

    glutPostRedisplay();
}
