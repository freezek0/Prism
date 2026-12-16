#pragma once

#include <cstring>
#include <cmath>

#include <engine/vector.hpp>
#include <engine/quaternion.hpp>

#define TO_RAD(deg) ((deg) * 0.0174532925f)

struct Matrix4x4
{
    float data[16];


    inline Matrix4x4() {}

    inline Matrix4x4(const float* src) {
        std::memcpy(&data, src, sizeof(float) * 16);
    }

    inline Matrix4x4(const Matrix4x4& other) {
        std::memcpy(&data, &other.data, sizeof(float)*16);
    }


    static Matrix4x4 createPositionMatrix(Vector3 position) {
        float src[16] = {
            1, 0, 0, 0,
            0, 1, 0, 0,
            0, 0, 1, 0,
            position.x, position.y, position.z, 1
        };

        return Matrix4x4(src);
    }

    static Matrix4x4 createRotationMatrix(const Quaternion& q) {
        float xx = q.x * q.x;
        float yy = q.y * q.y;
        float zz = q.z * q.z;
        float xy = q.x * q.y;
        float xz = q.x * q.z;
        float yz = q.y * q.z;
        float wx = q.w * q.x;
        float wy = q.w * q.y;
        float wz = q.w * q.z;

        float src[16] = {
            1.0f - 2.0f * (yy + zz),  2.0f * (xy + wz),         2.0f * (xz - wy),         0.0f,
            2.0f * (xy - wz),         1.0f - 2.0f * (xx + zz),  2.0f * (yz + wx),         0.0f,
            2.0f * (xz + wy),         2.0f * (yz - wx),         1.0f - 2.0f * (xx + yy),  0.0f,
            0.0f,                     0.0f,                     0.0f,                     1.0f
        };

        return Matrix4x4(src);
    }

    static Matrix4x4 createRotationX(float angleDeg) {
        float rad = TO_RAD(angleDeg);
        float c = cosf(rad), s = sinf(rad);
        float src[16] = {
            1.0f, 0.0f, 0.0f, 0.0f,
            0.0f,    c,    s, 0.0f,
            0.0f,   -s,    c, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        };
        return Matrix4x4(src);
    }

    static Matrix4x4 createRotationY(float angleDeg) {
        float rad = TO_RAD(angleDeg);
        float c = cosf(rad), s = sinf(rad);
        float src[16] = {
            c, 0.0f,   -s, 0.0f,
            0.0f, 1.0f, 0.0f, 0.0f,
            s, 0.0f,    c, 0.0f,
            0.0f, 0.0f, 0.0f, 1.0f
        };
        return Matrix4x4(src);
    }

    static Matrix4x4 createScaleMatrix(Vector3 scale) {
        float src[16] = {
            scale.x, 0, 0, 0,
            0, scale.y, 0, 0,
            0, 0, scale.z, 0,
            0, 0, 0, 1
        };

        return Matrix4x4(src);
    }

    static Matrix4x4 createPerspectiveMatrix(float fov, float aspect, float near, float far) {
        float fovRad = fov * 0.0174532925f;
        float tanHalfFov = std::tan(fovRad / 2.0f);
        float fn = far - near;

        float src[16] = {
            1.0f / (aspect * tanHalfFov),   0.0f,               0.0f,               0.0f,
            0.0f,                           1.0f / tanHalfFov,  0.0f,               0.0f,
            0.0f,                           0.0f,               far / fn,           1.0f,
            0.0f,                           0.0f,               -(far * near) / fn, 0.0f
        };

        return Matrix4x4(src);
    }


    inline Matrix4x4& operator=(const Matrix4x4& other) {
        if (this != &other) {
            std::memcpy(data, other.data, sizeof(float) * 16);
        }
        return *this;
    }


    inline Matrix4x4 operator*(const Matrix4x4& other) const {
        float src[16]; 

        for (int r = 0; r < 4; ++r) {
            for (int c = 0; c < 4; ++c) {
                src[r * 4 + c] = 
                    this->data[r * 4 + 0] * other.data[0 * 4 + c] +
                    this->data[r * 4 + 1] * other.data[1 * 4 + c] +
                    this->data[r * 4 + 2] * other.data[2 * 4 + c] +
                    this->data[r * 4 + 3] * other.data[3 * 4 + c];
            }
        }

        return Matrix4x4(src); 
    }
    inline void operator*=(const Matrix4x4& other) {
        *this = *this * other;
    }
};