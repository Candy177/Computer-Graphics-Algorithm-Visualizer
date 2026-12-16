// Matrix3.cpp - Person 2: manual homogeneous 3x3 matrices (requirement R3).
#include "Matrix3.h"
#include <cmath>

static const float PI_F = 3.14159265f;

Matrix3 identityMatrix()
{
    Matrix3 r = {{ {1, 0, 0}, {0, 1, 0}, {0, 0, 1} }};
    return r;
}

Matrix3 translationMatrix(float tx, float ty)
{
    Matrix3 r = identityMatrix();
    r.m[0][2] = tx;
    r.m[1][2] = ty;
    return r;
}

Matrix3 rotationMatrix(float degrees)
{
    float a = degrees * PI_F / 180.0f;
    float c = std::cos(a), s = std::sin(a);
    Matrix3 r = identityMatrix();
    r.m[0][0] = c;  r.m[0][1] = -s;
    r.m[1][0] = s;  r.m[1][1] =  c;
    return r;
}

Matrix3 scalingMatrix(float sx, float sy)
{
    Matrix3 r = identityMatrix();
    r.m[0][0] = sx;
    r.m[1][1] = sy;
    return r;
}

Matrix3 multiply(const Matrix3& a, const Matrix3& b)
{
    Matrix3 r;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++) {
            r.m[i][j] = 0;
            for (int k = 0; k < 3; k++)
                r.m[i][j] += a.m[i][k] * b.m[k][j];
        }
    return r;
}

void applyMatrix(const Matrix3& mat, float x, float y, float& outX, float& outY)
{
    // [x' y' w'] = M * [x y 1]
    outX = mat.m[0][0] * x + mat.m[0][1] * y + mat.m[0][2];
    outY = mat.m[1][0] * x + mat.m[1][1] * y + mat.m[1][2];
}

void rotateLinePoints(int& x1, int& y1, int& x2, int& y2, float degrees)
{
    float cx = (x1 + x2) / 2.0f;     // centre of the line
    float cy = (y1 + y2) / 2.0f;

    // move centre to origin -> rotate -> move back
    Matrix3 m = multiply(translationMatrix(cx, cy),
                multiply(rotationMatrix(degrees), translationMatrix(-cx, -cy)));

    float nx, ny;
    applyMatrix(m, (float)x1, (float)y1, nx, ny);
    x1 = (int)std::lround(nx);  y1 = (int)std::lround(ny);
    applyMatrix(m, (float)x2, (float)y2, nx, ny);
    x2 = (int)std::lround(nx);  y2 = (int)std::lround(ny);
}
