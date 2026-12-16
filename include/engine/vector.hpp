#pragma once

#include <cstdint>

struct Vector4 {
    float x,y,z,w;

    inline Vector4(float x,float y,float z,float w) : x(x),y(y),z(z),w(w) {}
    inline Vector4() : x(0.0f),y(0.0f),z(0.0f),w(0.0f) {}
    inline Vector4(const Vector4& other) {*this = other;}

    //V4
    inline Vector4 operator+(const Vector4& r) const {
        return Vector4(this->x+r.x,this->y+r.y,this->z+r.z,this->w+r.w);
    }
    inline Vector4 operator-(const Vector4& r) const {
        return Vector4(this->x-r.x,this->y-r.y,this->z-r.z,this->w-r.w);
    }
    inline Vector4 operator*(const Vector4& r) const {
        return Vector4(this->x*r.x,this->y*r.y,this->z*r.z,this->w*r.w);
    }
    inline Vector4 operator/(const Vector4& r) const {
        return Vector4(this->x+r.x,this->y+r.y,this->z/r.z,this->w/r.w);
    }

    //Float
    inline Vector4 operator+(const float& r) const {
        return Vector4(this->x+r,this->y+r,this->z+r,this->w+r);
    }
    inline Vector4 operator-(const float& r) const {
        return Vector4(this->x-r,this->y-r,this->z-r,this->w-r);
    }
    inline Vector4 operator*(const float& r) const {
        return Vector4(this->x*r,this->y*r,this->z*r,this->w*r);
    }
    inline Vector4 operator/(const float& r) const {
        return Vector4(this->x/r,this->y/r,this->z/r,this->w/r);
    }

    //=V4
    inline Vector4& operator+=(const Vector4& r) {
        this->x=this->x+r.x;
        this->y=this->y+r.y;
        this->z=this->z+r.z;
        this->w=this->w+r.w;
    }
    inline Vector4& operator-=(const Vector4& r) {
        this->x=this->x-r.x;
        this->y=this->y-r.y;
        this->z=this->z-r.z;
        this->w=this->w-r.w;
    }
    inline Vector4& operator*=(const Vector4& r) {
        this->x=this->x*r.x;
        this->y=this->y*r.y;
        this->z=this->z*r.z;
        this->w=this->w*r.w;
    }
    inline Vector4& operator/=(const Vector4& r) {
        this->x=this->x/r.x;
        this->y=this->y/r.y;
        this->z=this->z/r.z;
        this->w=this->w/r.w;
    }

    //=Float
    inline Vector4& operator+=(const float& r) {
        this->x=this->x+r;
        this->y=this->y+r;
        this->z=this->z+r;
        this->w=this->w+r;
    }
    inline Vector4& operator-=(const float& r) {
        this->x=this->x-r;
        this->y=this->y-r;
        this->z=this->z-r;
        this->w=this->w-r;
    }
    inline Vector4& operator*=(const float& r) {
        this->x=this->x*r;
        this->y=this->y*r;
        this->z=this->z*r;
        this->w=this->w*r;
    }
    inline Vector4& operator/=(const float& r) {
        this->x=this->x/r;
        this->y=this->y/r;
        this->z=this->z/r;
        this->w=this->w/r;
    }
};
struct Vector4I {
    int32_t x,y,z,w;

    inline Vector4I(int32_t x,int32_t y,int32_t z,int32_t w) : x(x),y(y),z(z),w(w) {}
    inline Vector4I() : x(0),y(0),z(0),w(0) {}
    inline Vector4I(const Vector4I& other) {*this = other;}

    //V4
    inline Vector4I operator+(const Vector4I& r) const {
        return Vector4I(this->x+r.x,this->y+r.y,this->z+r.z,this->w+r.w);
    }
    inline Vector4I operator-(const Vector4I& r) const {
        return Vector4I(this->x-r.x,this->y-r.y,this->z-r.z,this->w-r.w);
    }
    inline Vector4I operator*(const Vector4I& r) const {
        return Vector4I(this->x*r.x,this->y*r.y,this->z*r.z,this->w*r.w);
    }
    inline Vector4I operator/(const Vector4I& r) const {
        return Vector4I(this->x+r.x,this->y+r.y,this->z/r.z,this->w/r.w);
    }

    //Float
    inline Vector4I operator+(const int32_t& r) const {
        return Vector4I(this->x+r,this->y+r,this->z+r,this->w+r);
    }
    inline Vector4I operator-(const int32_t& r) const {
        return Vector4I(this->x-r,this->y-r,this->z-r,this->w-r);
    }
    inline Vector4I operator*(const int32_t& r) const {
        return Vector4I(this->x*r,this->y*r,this->z*r,this->w*r);
    }
    inline Vector4I operator/(const int32_t& r) const {
        return Vector4I(this->x/r,this->y/r,this->z/r,this->w/r);
    }

    //=V4
    inline Vector4I& operator+=(const Vector4I& r) {
        this->x=this->x+r.x;
        this->y=this->y+r.y;
        this->z=this->z+r.z;
        this->w=this->w+r.w;
    }
    inline Vector4I& operator-=(const Vector4I& r) {
        this->x=this->x-r.x;
        this->y=this->y-r.y;
        this->z=this->z-r.z;
        this->w=this->w-r.w;
    }
    inline Vector4I& operator*=(const Vector4I& r) {
        this->x=this->x*r.x;
        this->y=this->y*r.y;
        this->z=this->z*r.z;
        this->w=this->w*r.w;
    }
    inline Vector4I& operator/=(const Vector4I& r) {
        this->x=this->x/r.x;
        this->y=this->y/r.y;
        this->z=this->z/r.z;
        this->w=this->w/r.w;
    }

    //=int32_t
    inline Vector4I& operator+=(const int32_t& r) {
        this->x=this->x+r;
        this->y=this->y+r;
        this->z=this->z+r;
        this->w=this->w+r;
    }
    inline Vector4I& operator-=(const int32_t& r) {
        this->x=this->x-r;
        this->y=this->y-r;
        this->z=this->z-r;
        this->w=this->w-r;
    }
    inline Vector4I& operator*=(const int32_t& r) {
        this->x=this->x*r;
        this->y=this->y*r;
        this->z=this->z*r;
        this->w=this->w*r;
    }
    inline Vector4I& operator/=(const int32_t& r) {
        this->x=this->x/r;
        this->y=this->y/r;
        this->z=this->z/r;
        this->w=this->w/r;
    }
};

struct Vector3 {
    float x,y,z;

    inline Vector3(float x,float y,float z) : x(x),y(y),z(z) {}
    inline Vector3() : x(0.0f),y(0.0f),z(0.0f) {}
    inline Vector3(const Vector3& other) {*this = other;}

    //V3
    inline Vector3 operator+(const Vector3& r) const {
        return Vector3(this->x+r.x,this->y+r.y,this->z+r.z);
    }
    inline Vector3 operator-(const Vector3& r) const {
        return Vector3(this->x-r.x,this->y-r.y,this->z-r.z);
    }
    inline Vector3 operator*(const Vector3& r) const {
        return Vector3(this->x*r.x,this->y*r.y,this->z*r.z);
    }
    inline Vector3 operator/(const Vector3& r) const {
        return Vector3(this->x+r.x,this->y+r.y,this->z/r.z);
    }

    //Float
    inline Vector3 operator+(const float& r) const {
        return Vector3(this->x+r,this->y+r,this->z+r);
    }
    inline Vector3 operator-(const float& r) const {
        return Vector3(this->x-r,this->y-r,this->z-r);
    }
    inline Vector3 operator*(const float& r) const {
        return Vector3(this->x*r,this->y*r,this->z*r);
    }
    inline Vector3 operator/(const float& r) const {
        return Vector3(this->x/r,this->y/r,this->z/r);
    }

    //=V3
    inline Vector3& operator+=(const Vector3& r) {
        this->x=this->x+r.x;
        this->y=this->y+r.y;
        this->z=this->z+r.z;
    }
    inline Vector3& operator-=(const Vector3& r) {
        this->x=this->x-r.x;
        this->y=this->y-r.y;
        this->z=this->z-r.z;
    }
    inline Vector3& operator*=(const Vector3& r) {
        this->x=this->x*r.x;
        this->y=this->y*r.y;
        this->z=this->z*r.z;
    }
    inline Vector3& operator/=(const Vector3& r) {
        this->x=this->x/r.x;
        this->y=this->y/r.y;
        this->z=this->z/r.z;
    }

    //=Float
    inline Vector3& operator+=(const float& r) {
        this->x=this->x+r;
        this->y=this->y+r;
        this->z=this->z+r;
    }
    inline Vector3& operator-=(const float& r) {
        this->x=this->x-r;
        this->y=this->y-r;
        this->z=this->z-r;
    }
    inline Vector3& operator*=(const float& r) {
        this->x=this->x*r;
        this->y=this->y*r;
        this->z=this->z*r;
    }
    inline Vector3& operator/=(const float& r) {
        this->x=this->x/r;
        this->y=this->y/r;
        this->z=this->z/r;
    }
};
struct Vector3I {
    int32_t x,y,z;

    inline Vector3I(int32_t x,int32_t y,int32_t z) : x(x),y(y),z(z) {}
    inline Vector3I() : x(0),y(0),z(0) {}
    inline Vector3I(const Vector3I& other) {*this = other;}

    //V3
    inline Vector3I operator+(const Vector3I& r) const {
        return Vector3I(this->x+r.x,this->y+r.y,this->z+r.z);
    }
    inline Vector3I operator-(const Vector3I& r) const {
        return Vector3I(this->x-r.x,this->y-r.y,this->z-r.z);
    }
    inline Vector3I operator*(const Vector3I& r) const {
        return Vector3I(this->x*r.x,this->y*r.y,this->z*r.z);
    }
    inline Vector3I operator/(const Vector3I& r) const {
        return Vector3I(this->x+r.x,this->y+r.y,this->z/r.z);
    }

    //int32_t
    inline Vector3I operator+(const int32_t& r) const {
        return Vector3I(this->x+r,this->y+r,this->z+r);
    }
    inline Vector3I operator-(const int32_t& r) const {
        return Vector3I(this->x-r,this->y-r,this->z-r);
    }
    inline Vector3I operator*(const int32_t& r) const {
        return Vector3I(this->x*r,this->y*r,this->z*r);
    }
    inline Vector3I operator/(const int32_t& r) const {
        return Vector3I(this->x/r,this->y/r,this->z/r);
    }

    //=V3
    inline Vector3I& operator+=(const Vector3I& r) {
        this->x=this->x+r.x;
        this->y=this->y+r.y;
        this->z=this->z+r.z;
    }
    inline Vector3I& operator-=(const Vector3I& r) {
        this->x=this->x-r.x;
        this->y=this->y-r.y;
        this->z=this->z-r.z;
    }
    inline Vector3I& operator*=(const Vector3I& r) {
        this->x=this->x*r.x;
        this->y=this->y*r.y;
        this->z=this->z*r.z;
    }
    inline Vector3I& operator/=(const Vector3I& r) {
        this->x=this->x/r.x;
        this->y=this->y/r.y;
        this->z=this->z/r.z;
    }

    //=Iloat
    inline Vector3I& operator+=(const int32_t& r) {
        this->x=this->x+r;
        this->y=this->y+r;
        this->z=this->z+r;
    }
    inline Vector3I& operator-=(const int32_t& r) {
        this->x=this->x-r;
        this->y=this->y-r;
        this->z=this->z-r;
    }
    inline Vector3I& operator*=(const int32_t& r) {
        this->x=this->x*r;
        this->y=this->y*r;
        this->z=this->z*r;
    }
    inline Vector3I& operator/=(const int32_t& r) {
        this->x=this->x/r;
        this->y=this->y/r;
        this->z=this->z/r;
    }
};

struct Vector2 {
    float x,y;

    inline Vector2(float x,float y) : x(x),y(y) {}
    inline Vector2() : x(0.0f),y(0.0f) {}
    inline Vector2(const Vector2& other) {*this = other;}

    //V2
    inline Vector2 operator+(const Vector2& r) const {
        return Vector2(this->x+r.x,this->y+r.y);
    }
    inline Vector2 operator-(const Vector2& r) const {
        return Vector2(this->x-r.x,this->y-r.y);
    }
    inline Vector2 operator*(const Vector2& r) const {
        return Vector2(this->x*r.x,this->y*r.y);
    }
    inline Vector2 operator/(const Vector2& r) const {
        return Vector2(this->x/r.x,this->y/r.y);
    }

    //Float
    inline Vector2 operator+(const float& r) const {
        return Vector2(this->x+r,this->y+r);
    }
    inline Vector2 operator-(const float& r) const {
        return Vector2(this->x-r,this->y-r);
    }
    inline Vector2 operator*(const float& r) const {
        return Vector2(this->x*r,this->y*r);
    }
    inline Vector2 operator/(const float& r) const {
        return Vector2(this->x/r,this->y/r);
    }

    //=V2
    inline Vector2& operator+=(const Vector2& r) {
        this->x=this->x+r.x;
        this->y=this->y+r.y;
    }
    inline Vector2& operator-=(const Vector2& r) {
        this->x=this->x-r.x;
        this->y=this->y-r.y;
    }
    inline Vector2& operator*=(const Vector2& r) {
        this->x=this->x*r.x;
        this->y=this->y*r.y;
    }
    inline Vector2& operator/=(const Vector2& r) {
        this->x=this->x/r.x;
        this->y=this->y/r.y;
    }

    //=Float
    inline Vector2& operator+=(const float& r) {
        this->x=this->x+r;
        this->y=this->y+r;
    }
    inline Vector2& operator-=(const float& r) {
        this->x=this->x-r;
        this->y=this->y-r;
    }
    inline Vector2& operator*=(const float& r) {
        this->x=this->x*r;
        this->y=this->y*r;
    }
    inline Vector2& operator/=(const float& r) {
        this->x=this->x/r;
        this->y=this->y/r;
    }
};
struct Vector2I {
    int32_t x,y;

    inline Vector2I(int32_t x,int32_t y) : x(x),y(y) {}
    inline Vector2I() : x(0),y(0) {}
    inline Vector2I(const Vector2I& other) {*this = other;}

    //V2
    inline Vector2I operator+(const Vector2I& r) const {
        return Vector2I(this->x+r.x,this->y+r.y);
    }
    inline Vector2I operator-(const Vector2I& r) const {
        return Vector2I(this->x-r.x,this->y-r.y);
    }
    inline Vector2I operator*(const Vector2I& r) const {
        return Vector2I(this->x*r.x,this->y*r.y);
    }
    inline Vector2I operator/(const Vector2I& r) const {
        return Vector2I(this->x/r.x,this->y/r.y);
    }

    //int32_t
    inline Vector2I operator+(const int32_t& r) const {
        return Vector2I(this->x+r,this->y+r);
    }
    inline Vector2I operator-(const int32_t& r) const {
        return Vector2I(this->x-r,this->y-r);
    }
    inline Vector2I operator*(const int32_t& r) const {
        return Vector2I(this->x*r,this->y*r);
    }
    inline Vector2I operator/(const int32_t& r) const {
        return Vector2I(this->x/r,this->y/r);
    }

    //=V2
    inline Vector2I& operator+=(const Vector2I& r) {
        this->x=this->x+r.x;
        this->y=this->y+r.y;
    }
    inline Vector2I& operator-=(const Vector2I& r) {
        this->x=this->x-r.x;
        this->y=this->y-r.y;
    }
    inline Vector2I& operator*=(const Vector2I& r) {
        this->x=this->x*r.x;
        this->y=this->y*r.y;
    }
    inline Vector2I& operator/=(const Vector2I& r) {
        this->x=this->x/r.x;
        this->y=this->y/r.y;
    }

    //=int32_t
    inline Vector2I& operator+=(const int32_t& r) {
        this->x=this->x+r;
        this->y=this->y+r;
    }
    inline Vector2I& operator-=(const int32_t& r) {
        this->x=this->x-r;
        this->y=this->y-r;
    }
    inline Vector2I& operator*=(const int32_t& r) {
        this->x=this->x*r;
        this->y=this->y*r;
    }
    inline Vector2I& operator/=(const int32_t& r) {
        this->x=this->x/r;
        this->y=this->y/r;
    }
};