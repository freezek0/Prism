#pragma once

#include <cstdint>

struct Color {
    uint8_t r,g,b,a;

    inline Color(float r,float g,float b, float a) : r((int)(r*255)),g((int)(g*255)),b((int)(b*255)),a((int)(a*255)) {}
    inline Color(uint8_t r,uint8_t g,uint8_t b, uint8_t a) : r(r),g(g),b(b),a(a) {}
    inline Color(int r,int g,int b, int a) : r(r),g(g),b(b),a(a) {}
};