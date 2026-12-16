#include "MainEngine.h"
#include <GL/freeglut.h>

// ---- Teammates' interfaces (exactly the names fixed in the project plan) --
#ifdef HAVE_LINES
  #include "Lines.h"    // bresenhamLine(x1,y1,x2,y2), ddaLine(x1,y1,x2,y2)
  #include "Matrix3.h"  // rotateLinePoints(...)

#endif
#ifdef HAVE_CIRCLE
  #include "Circle.h"   // midpointCircle(cx,cy,r)
#endif
#ifdef HAVE_TEXTUI
  #include "TextUI.h"   // void textUIDraw();   status line + decision table
#endif
#ifdef HAVE_SCENE
  #include "Scene.h"    // void sceneDraw();  void sceneHandleMouse(int button,int x,int glY);
#endif

// ---- State definitions ----------------------------------------------------
bool g_isRunning = true;
int  g_currentStep = 0;
int  g_timerDelayMs = 180;
int  g_windowWidth = 900;
int  g_windowHeight = 650;
AlgorithmType g_activeAlgorithm = AlgorithmType::BRESENHAM;
std::vector<PixelStep> g_steps;

bool g_showHelp = false;

int g_x1 = 1,  g_y1 = 1,  g_x2 = 12, g_y2 = 7;   // default line
int g_cx = 10, g_cy = 10, g_radius = 8;          // default circle

// ---- Small helpers ----------------------------------------------------------
static std::vector<PixelStep> placeholderSteps() {
    // Used only while a teammate's module is not linked yet.
    std::vector<PixelStep> s;
    s.push_back({1, 1,  0.0f, "Start"});
    s.push_back({2, 1,  2.0f, "Move East"});
    s.push_back({3, 2, -2.0f, "Move North-East"});
    s.push_back({4, 2,  0.0f, "Move East"});
    s.push_back({5, 3, -4.0f, "Move North-East"});
    s.push_back({6, 3, -2.0f, "End"});
    return s;
}

static void drawText(float x, float y, const char* text, void* font = GLUT_BITMAP_9_BY_15) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c; ++c) glutBitmapCharacter(font, *c);
}

// ---- State management -----------------------------------------------------
void initEngineState(const std::vector<PixelStep>& steps, int delayMs) {
    g_steps = steps;
    g_currentStep = 0;
    g_timerDelayMs = (delayMs < 30) ? 30 : delayMs;
    g_isRunning = true;
}

void initEngine(int delayMs) {
    initEngineState(std::vector<PixelStep>(), delayMs);
    recomputeSteps();
}

const char* algorithmName(AlgorithmType algo) {
    switch (algo) {
        case AlgorithmType::BRESENHAM:       return "Bresenham Line";
        case AlgorithmType::DDA:             return "DDA Line";
        case AlgorithmType::MIDPOINT_CIRCLE: return "Midpoint Circle";
    }
    return "";
}

// Runs the ACTIVE algorithm on the current inputs and restarts the animation.
void recomputeSteps() {
    switch (g_activeAlgorithm) {
        case AlgorithmType::BRESENHAM:
#ifdef HAVE_LINES
            g_steps = bresenhamLine(g_x1, g_y1, g_x2, g_y2);
#else
            g_steps = placeholderSteps();
#endif
            break;
        case AlgorithmType::DDA:
#ifdef HAVE_LINES
            g_steps = ddaLine(g_x1, g_y1, g_x2, g_y2);
#else
            g_steps = placeholderSteps();
#endif
            break;
        case AlgorithmType::MIDPOINT_CIRCLE:
#ifdef HAVE_CIRCLE
            g_steps = midpointCircle(g_cx, g_cy, g_radius);
#else
            g_steps = placeholderSteps();
#endif
            break;
    }
    g_currentStep = 0;
    g_isRunning = true;
    glutPostRedisplay();
}

void setLinePoints(int x1, int y1, int x2, int y2) {
    g_x1 = x1; g_y1 = y1; g_x2 = x2; g_y2 = y2;
    if (g_activeAlgorithm != AlgorithmType::MIDPOINT_CIRCLE) recomputeSteps();
}

void setCircleParams(int cx, int cy, int r) {
    g_cx = cx; g_cy = cy; g_radius = (r < 1) ? 1 : r;
    if (g_activeAlgorithm == AlgorithmType::MIDPOINT_CIRCLE) recomputeSteps();
}

void setAlgorithm(AlgorithmType algo) {
    g_activeAlgorithm = algo;
    recomputeSteps();   // computes steps with the new algorithm, restarts at step 0
}

void togglePause() {
    g_isRunning = !g_isRunning;
    glutPostRedisplay();
}

void resetSteps() {
    g_currentStep = 0;
    g_isRunning = false;
    glutPostRedisplay();
}

void stepForward() {
    if (g_steps.empty()) return;
    g_isRunning = false;
    if (g_currentStep < static_cast<int>(g_steps.size()) - 1) {
        g_currentStep++;
    }
    glutPostRedisplay();
}

void stepBackward() {
    if (g_steps.empty()) return;
    g_isRunning = false;
    if (g_currentStep > 0) {
        g_currentStep--;
    }
    glutPostRedisplay();
}

void adjustSpeed(int deltaMs) {
    g_timerDelayMs += deltaMs;
    if (g_timerDelayMs < 30)   g_timerDelayMs = 30;
    if (g_timerDelayMs > 1000) g_timerDelayMs = 1000;
}

void toggleHelp() {
    g_showHelp = !g_showHelp;
    glutPostRedisplay();
}

// ---- Help overlay (F1) ------------------------------------------------------
static void drawHelpOverlay() {
    const float w = 460.0f, h = 300.0f;
    float x0 = 20.0f, y0 = static_cast<float>(g_windowHeight) - 20.0f - h;
    if (y0 < 0.0f) y0 = 0.0f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.82f);
    glBegin(GL_QUADS);
        glVertex2f(x0, y0);       glVertex2f(x0 + w, y0);
        glVertex2f(x0 + w, y0 + h); glVertex2f(x0, y0 + h);
    glEnd();
    glDisable(GL_BLEND);

    glColor3f(1.0f, 0.85f, 0.25f);
    float ty = y0 + h - 25.0f;
    drawText(x0 + 15, ty, "CONTROLS  (F1 = close)");

    static const char* lines[] = {
        "Space / P     Pause / Resume",
        "R             Reset to first step",
        "1 / 2 / 3     Bresenham / DDA / Circle",
        "Right / Left  Step forward / back",
        "Up / Down     Faster / Slower",
        "Mouse L-click  Start point / centre",
        "Mouse R-click  End point / radius",
        "Q / E         Rotate line",
        "Z / X         Zoom grid",
        "Esc           Exit"
    };
    glColor3f(1.0f, 1.0f, 1.0f);
    for (int i = 0; i < 10; ++i) {
        ty -= 24.0f;
        drawText(x0 + 15, ty, lines[i]);
    }
}

// ---- Callbacks ------------------------------------------------------------------
void displayCallback() {
    glClearColor(0.10f, 0.12f, 0.16f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

#ifdef HAVE_SCENE
    sceneDraw();                 // Person 4: grid, pixels, colours, cursor
#else
    // Temporary placeholder: one green square = the current step.
    if (!g_steps.empty() && g_currentStep >= 0 &&
        g_currentStep < static_cast<int>(g_steps.size())) {
        const PixelStep& cur = g_steps[g_currentStep];
        float cell = 30.0f;
        float sx = 100.0f + cur.x * cell;
        float sy = 100.0f + cur.y * cell;
        glColor3f(0.20f, 0.80f, 0.50f);
        glBegin(GL_QUADS);
            glVertex2f(sx, sy);             glVertex2f(sx + cell, sy);
            glVertex2f(sx + cell, sy + cell); glVertex2f(sx, sy + cell);
        glEnd();
    }
#endif

#ifdef HAVE_TEXTUI
    textUIDraw();                // Person 3: algorithm name, step, p, table, status
#endif

    if (g_showHelp) {
        drawHelpOverlay();
    } else {
        glColor3f(0.65f, 0.70f, 0.75f);
        drawText(10.0f, 10.0f, "F1: Help", GLUT_BITMAP_HELVETICA_12);
    }

    glutSwapBuffers();           // double buffering -> no flicker
}

void reshapeCallback(int w, int h) {
    if (h == 0) h = 1;
    g_windowWidth = w;
    g_windowHeight = h;

    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, static_cast<double>(w), 0.0, static_cast<double>(h));
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void stepTimerCallback(int value) {
    // NO drawing here: only advance the step index and request a redraw.
    if (g_isRunning && !g_steps.empty()) {
        if (g_currentStep < static_cast<int>(g_steps.size()) - 1) {
            g_currentStep++;
        } else {
            g_isRunning = false;     // reached the last step
        }
        glutPostRedisplay();
    }
    glutTimerFunc(g_timerDelayMs, stepTimerCallback, value);
}

void keyboardCallback(unsigned char key, int x, int y) {
    (void)x; (void)y;

    switch (key) {
        case ' ':
        case 'p':
        case 'P':
            togglePause();
            break;

        case 'r':
        case 'R':
            resetSteps();
            break;

        case '1': setAlgorithm(AlgorithmType::BRESENHAM);       break;
        case '2': setAlgorithm(AlgorithmType::DDA);             break;
        case '3': setAlgorithm(AlgorithmType::MIDPOINT_CIRCLE); break;

        case 27: // Esc
            glutLeaveMainLoop();     // if undefined in your freeglut: exit(0); + #include <cstdlib>
            break;

        // Q/E (Person 2, rotation) and Z/X (Person 4, zoom) are intentionally
        // NOT consumed here; connect them when those modules arrive.
#ifdef HAVE_LINES
// Person 2: rotate the line around its centre (manual 3x3 matrix)
case 'q':
case 'Q':
    rotateLinePoints(g_x1, g_y1, g_x2, g_y2, -15);
    if (g_activeAlgorithm != AlgorithmType::MIDPOINT_CIRCLE) recomputeSteps();
    break;

case 'e':
case 'E':
    rotateLinePoints(g_x1, g_y1, g_x2, g_y2, 15);
    if (g_activeAlgorithm != AlgorithmType::MIDPOINT_CIRCLE) recomputeSteps();
    break;
#endif

        // Z/X (Person 4, zoom) are intentionally NOT consumed here;
        // connect them when that module arrives.
        default:
            break;
    }
}

void specialCallback(int key, int x, int y) {
    (void)x; (void)y;

    switch (key) {
        case GLUT_KEY_F1:    toggleHelp();       break;
        case GLUT_KEY_RIGHT: stepForward();      break;
        case GLUT_KEY_LEFT:  stepBackward();     break;
        case GLUT_KEY_UP:    adjustSpeed(-30);   break;  // faster = shorter delay
        case GLUT_KEY_DOWN:  adjustSpeed(30);    break;  // slower = longer delay
        default: break;
    }
}

void mouseCallback(int button, int state, int x, int y) {
    if (state != GLUT_DOWN) return;

    int glY = g_windowHeight - y;    // screen (top-down) -> OpenGL (bottom-up)

#ifdef HAVE_SCENE
    // Person 4 converts pixels -> grid cells, then calls
    // setLinePoints(...) or setCircleParams(...) declared in MainEngine.h.
    sceneHandleMouse(button, x, glY);
#else
    (void)button; (void)x; (void)glY;
#endif
    glutPostRedisplay();
}
