/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Vector2D
*/

#include "Vector2D.hpp"

Vector2D::Vector2D()
{
    u = 0;
    v = 0;
}

Vector2D::Vector2D(const Vector2D &a)
{
    u = a.u;
    v = a.v;
}

Vector2D::Vector2D(float a, float b)
{
    u = a;
    v = b;
}

Vector2D::Vector2D(float f)
{
    u = f;
    v = f;
}

Vector2D& Vector2D::operator=(const Vector2D &a)
{
    u = a.u;
    this->v = a.v;
    return *this;
}
