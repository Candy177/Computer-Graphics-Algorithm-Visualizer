# Person 1 – Main / Keyboard / Animation / Integration (completed)

## Files
`MainEngine.h`, `MainEngine.cpp`, `main.cpp` (replace your current ones).

## What was done (matches the project plan, section 4)
| Plan item | Where |
|---|---|
| Window with GLUT_DOUBLE + glutSwapBuffers, register all callbacks | `main.cpp`, end of `displayCallback` |
| Step runner with glutTimerFunc, no drawing in timer, glutPostRedisplay | `stepTimerCallback` |
| Keyboard: P/Space, R, Esc, 1/2/3 | `keyboardCallback` |
| Special keys: Left/Right step, Up/Down speed | `specialCallback` |
| **F1 shows instructions** (new) | `GLUT_KEY_F1 -> toggleHelp()`, `drawHelpOverlay()` |
| **1/2/3 really switch algorithm** (was TODO) | `setAlgorithm -> recomputeSteps()` |
| **Merge hooks for teammates** (new) | `HAVE_*` switches in `MainEngine.h` |

## Integration contract (announce in the group before merging!)
Uncomment the switch when the teammate's files are added to the project:
* `HAVE_LINES`  -> `Lines.h` declares `bresenhamLine`, `ddaLine` (and includes `MainEngine.h` for `PixelStep`; do NOT redefine it).
* `HAVE_CIRCLE` -> `Circle.h` declares `midpointCircle(cx,cy,r)`.
* `HAVE_TEXTUI` -> `TextUI.h` declares `void textUIDraw();` (uses `g_steps`, `g_currentStep`, `g_isRunning`, `g_activeAlgorithm`, `algorithmName()`).
* `HAVE_SCENE`  -> `Scene.h` declares `void sceneDraw();` and `void sceneHandleMouse(int button,int x,int glY);`.
  Scene converts pixels to grid cells, then calls `setLinePoints(...)` (line) or `setCircleParams(...)` (circle) – these recompute the steps.

Q/E (rotation, Person 2) and Z/X (zoom, Person 4) are NOT consumed by the engine; the F1 help already lists them.

## Git workflow for the merge (leader)
1. `main` branch = only working versions. Each person: `git checkout -b person2-lines` etc.
2. Merge one at a time: `git checkout main && git merge person2-lines`, build, run, then `git commit`/tag; then the next person.
3. Conflict? Git marks `<<<<<<<` / `=======` / `>>>>>>>`. Keep both sides' needed code, delete markers, build, test, `git add <file>`, `git commit`.
4. Typical conflicts: duplicate `struct PixelStep`, two `main()` functions, same function names. Fix: one `PixelStep` (MainEngine.h only), one `main` (main.cpp only).
5. After every working feature: commit.

## Testing standalone (all switches commented)
Green square moves through 6 steps every 250 ms. Check: Space/P, R, 1/2/3 (restarts), Left/Right, Up/Down, F1, click, Esc.
