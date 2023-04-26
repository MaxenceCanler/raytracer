/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Vector2D
*/

#ifndef VECTOR2D_HPP_
    #define VECTOR2D_HPP_

class Vector2D
{
    public:
        float u, v;

        Vector2D();
        Vector2D(const Vector2D& v);
        Vector2D(float u, float v);
        Vector2D(float f);

        ~Vector2D() = default;

        Vector2D& operator =(const Vector2D& v);
};

#endif /* !VECTOR2D_HPP_ */
