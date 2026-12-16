Person 2 – Lines (Bresenham + DDA) / Matrix3 / Rotation Q-E (completed)

Files
Lines.h, Lines.cpp, Matrix3.h, Matrix3.cpp (new).
Small edits in Person 1's files: MainEngine.h (HAVE_LINES enabled),
MainEngine.cpp (#include "Matrix3.h" + Q/E cases in keyboardCallback).

What was done (matches the project plan)
Plan item                                      Where
Bresenham line, by hand, all slopes/directions Lines.cpp -> bresenhamLine
DDA line, by hand                              Lines.cpp -> ddaLine
Decision parameter recorded in every step      PixelStep.param (int p for Bresenham,
                                               exact minor coordinate for DDA)
Manual 3x3 homogeneous matrices (R3)           Matrix3.cpp (translate / rotate / scale /
                                               multiply / applyMatrix)
Rotate the line around its centre (Q / E)      rotateLinePoints + keyboardCallback

Integration contract
- Lines.h includes MainEngine.h for PixelStep (not redefined).
- std::vector<PixelStep> bresenhamLine(int x1,int y1,int x2,int y2);
  std::vector<PixelStep> ddaLine(int x1,int y1,int x2,int y2);
- void rotateLinePoints(int& x1,int& y1,int& x2,int& y2,float degrees);
  E = +15 degrees, Q = -15 degrees, then recomputeSteps() (line algorithms only).
- Add Lines.cpp and Matrix3.cpp to the Code::Blocks project, and keep
  #define HAVE_LINES enabled.
- Person 4 can reuse translationMatrix / scalingMatrix / multiply / applyMatrix
  from Matrix3.h if useful. Z/X (zoom) are still NOT consumed by the engine.

How it was tested
- Console test (not in the repo): (0,0)->(10,4) gives 11 pixels with p = -2, 6, -6, 2, ...;
  steep, negative-slope, right-to-left, and single-point lines also give the right count.
- In the program with HAVE_LINES only: the default line (1,1)->(12,7) runs 12 steps
  and ends at (12,7) (the placeholder has only 6 steps).
- Bresenham and DDA choose the same pixels for most lines; a few lines differ by one pixel.

Known limitation
- Each Q/E press rounds the endpoints to integers, so many rotations in a row can
  slowly shrink or distort the line.

Requirements covered: R2 (line algorithms), R3 (manual homogeneous matrix), part of R4.
