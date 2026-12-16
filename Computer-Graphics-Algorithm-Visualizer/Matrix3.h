#ifndef MATRIX3_H
#define MATRIX3_H

// 3x3 homogeneous matrix for 2D transformations (written by hand).
// A point (x, y) is used as the column vector (x, y, 1).
struct Matrix3 {
    float m[3][3];
};

Matrix3 identityMatrix();
Matrix3 translationMatrix(float tx, float ty);
Matrix3 rotationMatrix(float degrees);              // around the origin
Matrix3 scalingMatrix(float sx, float sy);          // around the origin
Matrix3 multiply(const Matrix3& a, const Matrix3& b);   // a * b
void    applyMatrix(const Matrix3& mat, float x, float y, float& outX, float& outY);

// Rotates the line (x1,y1)-(x2,y2) around its own centre, using
// T(centre) * R * T(-centre). Results are rounded to grid points.
void rotateLinePoints(int& x1, int& y1, int& x2, int& y2, float degrees);

#endif
