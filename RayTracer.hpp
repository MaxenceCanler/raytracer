/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** RayTracer
*/

#ifndef RAYTRACER_HPP_
    #define RAYTRACER_HPP_
    // In order to prevent bouncing rays self-intersecting
    #define RAY_T_MIN 0.0001f
    // 'Infinite' distance, used as a default value
    #define RAY_T_MAX 1.0e30f
    #include "Vector3D.hpp"

class Ray {
public:
        Ray();
        Ray(const Ray &other);
        Ray(const Point3D &origin, const Vector3D &direction);
        ~Ray() = default;
        Ray& operator=(const Ray& other);
        Point3D origin;
        Vector3D direction;
    protected:
    private:
};

#endif /* !RAYTRACER_HPP_ */
