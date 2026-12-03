#ifndef VMATH_H
#define VMATH_H

#include <math.h>

typedef float mat4[16];

static void mat4_identity(mat4 m) {
    for(int i=0; i<16; i++) m[i] = 0.0f;
    m[0] = 1.0f; m[5] = 1.0f; m[10] = 1.0f; m[15] = 1.0f;
}

static void mat4_multiply(mat4 out, const mat4 a, const mat4 b) {
    mat4 temp;
    for(int c = 0; c < 4; c++) {
        for(int r = 0; r < 4; r++) {
            temp[c*4 + r] = 0.0f;
            for(int k = 0; k < 4; k++) {
                temp[c*4 + r] += a[k*4 + r] * b[c*4 + k];
            }
        }
    }
    for(int i=0; i<16; i++) out[i] = temp[i];
}

static void mat4_translate(mat4 m, float x, float y, float z) {
    for(int i=0; i<4; i++) {
        m[12+i] = m[0+i]*x + m[4+i]*y + m[8+i]*z + m[12+i];
    }
}

static void mat4_perspective(mat4 m, float fovy, float aspect, float near, float far) {
    mat4_identity(m);
    float rad = fovy * (M_PI / 180.0f);
    float f = 1.0f / tanf(rad / 2.0f);
    m[0] = f / aspect;
    m[5] = f;
    m[10] = (far + near) / (near - far);
    m[11] = -1.0f;
    m[14] = (2.0f * far * near) / (near - far);
    m[15] = 0.0f;
}

static void mat4_rotateX(mat4 m, float angle) {
    mat4_identity(m);
    float rad = angle * (M_PI / 180.0f);
    m[5] = cosf(rad);
    m[6] = sinf(rad);
    m[9] = -sinf(rad);
    m[10] = cosf(rad);
}

static void mat4_rotateY(mat4 m, float angle) {
    mat4_identity(m);
    float rad = angle * (M_PI / 180.0f);
    m[0] = cosf(rad);
    m[2] = -sinf(rad);
    m[8] = sinf(rad);
    m[10] = cosf(rad);
}

static void mat4_scale(mat4 m, float x, float y, float z) {
    mat4_identity(m);
    m[0] = x;
    m[5] = y;
    m[10] = z;
}

static void mat4_rotateZ(mat4 m, float angle) {
    mat4_identity(m);
    float rad = angle * (M_PI / 180.0f);
    m[0] = cosf(rad);
    m[1] = sinf(rad);
    m[4] = -sinf(rad);
    m[5] = cosf(rad);
}

#endif
