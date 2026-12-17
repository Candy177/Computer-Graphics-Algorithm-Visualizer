
#include "TextUI.h"
#include <GL/freeglut.h>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>

using namespace std;

// Draw text on screen
void drawText(float x, float y, const string& text)
{
    glRasterPos2f(x, y);

    for (int i = 0; i < (int)text.length(); i++)
    {
        glutBitmapCharacter(GLUT_BITMAP_8_BY_13, text[i]);
    }
}

// Draw background panel
static void drawUIPanel(float x, float y, float w, float h)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glColor4f(0.04f, 0.05f, 0.08f, 0.94f);

    glBegin(GL_QUADS);
        glVertex2f(x, y);
        glVertex2f(x + w, y);
        glVertex2f(x + w, y + h);
        glVertex2f(x, y + h);
    glEnd();

    glDisable(GL_BLEND);
}

// Main Text UI
void textUIDraw()
{
    float x = 15.0f;
    float y = (float)g_windowHeight - 25.0f;

    // Panel dimensions
    float panelWidth = 620.0f;
    float panelHeight = 245.0f;

    // Draw panel
    drawUIPanel(
        5.0f,
        (float)g_windowHeight - panelHeight - 5.0f,
        panelWidth,
        panelHeight
    );

    // Algorithm name
    glColor3f(0.3f, 0.85f, 1.0f);

    drawText(
        x, y,
        string("Algorithm: ") + algorithmName(g_activeAlgorithm)
    );

    y -= 22.0f;

    // Running status
    glColor3f(0.3f, 1.0f, 0.5f);

    string status = g_isRunning ? "Running" : "Paused";

    drawText(x, y, "Status: " + status);

    y -= 22.0f;

    // Current step
    glColor3f(1.0f, 0.75f, 0.25f);

    drawText(
        x, y,
        "Current Step: " +
        to_string(g_currentStep + 1)
    );

    y -= 27.0f;

    // Table header
    glColor3f(1.0f, 1.0f, 1.0f);

    drawText(x, y, "Step");
    drawText(x + 65, y, "X");
    drawText(x + 115, y, "Y");
    drawText(x + 165, y, "P");
    drawText(x + 260, y, "Note");

    y -= 7.0f;

    // Header separator
    glColor3f(0.4f, 0.5f, 0.6f);

    glBegin(GL_LINES);
        glVertex2f(x, y);
        glVertex2f(x + 590, y);
    glEnd();

    y -= 15.0f;

    // Empty steps
    if (g_steps.empty())
    {
        glColor3f(1.0f, 0.5f, 0.4f);
        drawText(x, y, "No steps available");
        return;
    }

    // Display up to 8 steps
    int first = max(0, g_currentStep - 7);
    int last = min((int)g_steps.size(), first + 8);

    for (int i = first; i < last; i++)
    {
        const PixelStep& step = g_steps[i];

        ostringstream param;
        param << fixed << setprecision(2) << step.param;

        // Highlight current step
        if (i == g_currentStep)
            glColor3f(1.0f, 0.35f, 0.3f);
        else
            glColor3f(0.85f, 0.9f, 0.95f);

        drawText(x, y, to_string(i + 1));
        drawText(x + 65, y, to_string(step.x));
        drawText(x + 115, y, to_string(step.y));
        drawText(x + 165, y, param.str());

        // Limit note length
        string note = step.note;

        if (note.length() > 40)
            note = note.substr(0, 37) + "...";

        drawText(x + 260, y, note);

        y -= 18.0f;
    }
}
