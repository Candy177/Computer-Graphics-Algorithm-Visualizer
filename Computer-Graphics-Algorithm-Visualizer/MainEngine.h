#ifndef MAIN_ENGINE_H
#define MAIN_ENGINE_H

#include <vector>
#include <string>

// =====================================================================
//  INTEGRATION SWITCHES  (Person 1 = merge leader)
//  Un-comment each line ONLY when that teammate's files are in the
//  Code::Blocks project. With all of them commented, the program runs
//  standalone using placeholder data (so Person 1 can test alone).
// =====================================================================
//#define HAVE_LINES    // Lines.h / Lines.cpp   (Person 2)
//#define HAVE_CIRCLE   // Circle.h / Circle.cpp (Person 3)
//#define HAVE_TEXTUI   // TextUI.h / TextUI.cpp (Person 3)
//#define HAVE_SCENE    // Scene.h / Scene.cpp   (Person 4)

// The ONE shared struct (defined only here, as the project plan requires).
struct PixelStep {
    int x, y;         // pixel chosen in this step
    float param;      // decision parameter (p) or error
    std::string note; // short description shown on screen
};

enum class AlgorithmType {
    BRESENHAM = 1,
    DDA = 2,
    MIDPOINT_CIRCLE = 3
};

// ---- Shared state -------------------------------------------------------
extern bool g_isRunning;
extern int  g_currentStep;
extern int  g_timerDelayMs;
extern int  g_windowWidth;
extern int  g_windowHeight;
extern AlgorithmType g_activeAlgorithm;
extern std::vector<PixelStep> g_steps;

extern bool g_showHelp;               // F1 overlay on/off

// Inputs of the algorithms, in GRID coordinates (set by Scene via mouse)
extern int g_x1, g_y1, g_x2, g_y2;    // line start / end
extern int g_cx, g_cy, g_radius;      // circle centre / radius

// ---- State management ---------------------------------------------------
void initEngine(int delayMs = 250);   // call once from main()
void initEngineState(const std::vector<PixelStep>& steps, int delayMs = 180);
void recomputeSteps();                // re-run the ACTIVE algorithm on current inputs
void setLinePoints(int x1, int y1, int x2, int y2);   // Scene calls after 2nd click
void setCircleParams(int cx, int cy, int r);          // Scene calls after 2nd click
void setAlgorithm(AlgorithmType algo);
const char* algorithmName(AlgorithmType algo);
void togglePause();
void resetSteps();
void stepForward();
void stepBackward();
void adjustSpeed(int deltaMs);
void toggleHelp();

// ---- freeglut callbacks -------------------------------------------------
void displayCallback();
void reshapeCallback(int w, int h);
void stepTimerCallback(int value);
void keyboardCallback(unsigned char key, int x, int y);
void specialCallback(int key, int x, int y);
void mouseCallback(int button, int state, int x, int y);

#endif
