//
// Created by victor on 4/25/23.
//

#include "Color.hpp"
#include <iostream>

Color::Color() : r(0), g(0), b(0)
{
}

Color::Color(int rr, int gg, int bb) : r(rr), g(gg), b(bb)
{
}

void Color::clamp(int min, int max) {
    if (r < min) r = min;
    if (g < min) g = min;
    if (b < min) b = min;

    if (r > max) r = max;
    if (g > max) g = max;
    if (b > max) b = max;
}

Color& Color::operator=(const Color& c) {
    r = c.r;
    g = c.g;
    b = c.b;
    return *this;
}

Color& Color::operator+=(const Color& c) {
    r += c.r;
    g += c.g;
    b += c.b;
    return *this;
}

Color& Color::operator/=(float f) {
    r /= f;
    g /= f;
    b /= f;
    return *this;
}

Color& Color::operator*=(const Color& c) {
    r *= c.r;
    g *= c.g;
    b *= c.b;
    return *this;
}

Color& Color::operator*=(float f) {
    r *= f;
    g *= f;
    b *= f;
    return *this;
}
