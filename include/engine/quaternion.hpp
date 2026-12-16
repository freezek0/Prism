#pragma once
#include <cmath>

#include <engine/vector.hpp>

struct Quaternion {
    float x = 0;
    float y = 0;
    float z = 0;
    float w = 1;

    Quaternion() = default;
    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    static Quaternion axisAngle(const Vector3& axis, float angleDeg) {
        float halfRad = (angleDeg * 0.0174532925f) * 0.5f;
        float s = sinf(halfRad);
        return Quaternion(
            axis.x * s,
            axis.y * s,
            axis.z * s,
            cosf(halfRad)
        );
    }

    static Quaternion euler(const Vector3& eulerDeg) {
        Quaternion qy = axisAngle(Vector3(0.0f, 1.0f, 0.0f), eulerDeg.y);
        Quaternion qx = axisAngle(Vector3(1.0f, 0.0f, 0.0f), eulerDeg.x);
        Quaternion qz = axisAngle(Vector3(0.0f, 0.0f, 1.0f), eulerDeg.z);
        return (qy * qx * qz).normalized();
    }

    Vector3 getEuler() const {
        const float RAD_TO_DEG = 57.2957795f;
        Vector3 angles;

        float sinp = 2.0f * (w * x - y * z);
        if (sinp >= 1.0f) {
            angles.x = 90.0f;
        } else if (sinp <= -1.0f) {
            angles.x = -90.0f;
        } else {
            angles.x = asinf(sinp) * RAD_TO_DEG;
        }

        float siny_cosp = 2.0f * (x * z + w * y);
        float cosy_cosp = 1.0f - 2.0f * (x * x + y * y);
        angles.y = atan2f(siny_cosp, cosy_cosp) * RAD_TO_DEG;

        float sinr_cosp = 2.0f * (x * y + w * z);
        float cosr_cosp = 1.0f - 2.0f * (x * x + z * z);
        angles.z = atan2f(sinr_cosp, cosr_cosp) * RAD_TO_DEG;

        return angles;
    }

    Quaternion operator*(const Quaternion& r) const {
        return Quaternion(
            w * r.x + x * r.w + y * r.z - z * r.y,
            w * r.y - x * r.z + y * r.w + z * r.x,
            w * r.z + x * r.y - y * r.x + z * r.w,
            w * r.w - x * r.x - y * r.y - z * r.z
        );
    }

    Vector3 rotateVector3(const Vector3& v) const {
        Vector3 u(x, y, z);
        Vector3 t(
            2.0f * (u.y * v.z - u.z * v.y),
            2.0f * (u.z * v.x - u.x * v.z),
            2.0f * (u.x * v.y - u.y * v.x)
        );
        return Vector3(
            v.x + w * t.x + (u.y * t.z - u.z * t.y),
            v.y + w * t.y + (u.z * t.x - u.x * t.z),
            v.z + w * t.z + (u.x * t.y - u.y * t.x)
        );
    }

    void rotate(const Vector3& v) {
        Quaternion delta = Quaternion::euler(v);
        *this = (*this * delta).normalized();
    }

    Quaternion conjugate() const {
        return Quaternion(-x, -y, -z, w);
    }
    Quaternion normalized() const {
        float len = sqrtf(x * x + y * y + z * z + w * w);
        if (len > 0.00001f) {
            float invLen = 1.0f / len;
            return Quaternion(x * invLen, y * invLen, z * invLen, w * invLen);
        }
        return Quaternion();
    }
};
