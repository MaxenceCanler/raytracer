/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** RayTracer
*/

#include "RayTracer.hpp"

Ray::Ray()
{
    origin = Point3D(0, 0, 0);
    direction = Vector3D();
}


Ray::Ray(const Ray& r)
{
    origin = r.origin;
    direction = r.direction;
}


Ray::Ray(const Point3D& a, const Vector3D& b)
{
    origin = a;
    direction = b;
}

Ray& Ray::operator=(const Ray &other)
{
	origin = other.origin;
	direction = other.direction;
	return *this;
}
