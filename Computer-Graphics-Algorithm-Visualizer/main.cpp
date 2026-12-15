#include <GL/freeglut.h>
#include "MainEngine.h"

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);   // double buffering
    glutInitWindowSize(g_windowWidth, g_windowHeight);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("Algorithm Visualizer (DDA - Bresenham - Midpoint Circle)");

    initEngine(250);   // computes the first algorithm's steps (placeholder until merged)

    glutDisplayFunc(displayCallback);
    glutReshapeFunc(reshapeCallback);
    glutKeyboardFunc(keyboardCallback);
    glutSpecialFunc(specialCallback);
    glutMouseFunc(mouseCallback);

    glutTimerFunc(g_timerDelayMs, stepTimerCallback, 0);

    glutMainLoop();
    return 0;
}
