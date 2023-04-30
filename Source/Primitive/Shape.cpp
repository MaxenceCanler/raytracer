//
// Created by victor on 4/24/23.
//

#include "Shape.hpp"

Plane::Plane(Point3D origin, Vector3D n, int index_material)
{
    _position = origin;
    _normal = n;
    _index_material = index_material;
}

bool Plane::hits(Ray ray) const
{
    float intersect = dot(ray.direction, _normal);
    if (intersect == 0.0f)
        return false;

    float t = dot(_position - ray.origin, _normal) / intersect;

    if (t <= RAY_T_MIN || t >= RAY_T_MAX)
        return false;
    return true;
}

float Plane::get_hits_distance(Ray ray) const
{
    float intersect = dot(ray.direction, _normal);
    float t = dot(_position - ray.origin, _normal) / intersect;
    return t;
}

Point3D Plane::get_hits_point(Ray ray) const
{
    float intersect = dot(ray.direction, _normal);
    float t = dot(_position - ray.origin, _normal) / intersect;
    return vector_to_point(ray.origin + ray.direction * t);
}

int Plane::get_material() const
{
    return _index_material;
}

Vector3D Plane::get_normal(Point3D& intersection_point) const
{
    return _normal;
}

Sphere::Sphere(Point3D center, float radius, int index_material) : _center(center), _radius(radius), _index_material(index_material)
{
}

bool Sphere::hits(Ray ray) const
{
    Ray tmpRay = ray;
    tmpRay.origin -= _center;

    float a = tmpRay.direction.length2();
    float b = 2 * dot(tmpRay.direction, tmpRay.origin);
    float c = tmpRay.origin.length2() - sqr(_radius);

    float discrminant = sqr(b) - 4.0F * a * c;

    if (discrminant < 0.0F)
        return false;

    float t0 = (-b - sqrt(discrminant)) / (2 * a);
    if (t0 > RAY_T_MIN && t0 < RAY_T_MAX) {
        return true;
    }

    float t1 = (-b + sqrt(discrminant)) / (2 * a);
    if (t1 > RAY_T_MIN && t1 < RAY_T_MAX) {
        return true;
    }
    return false;
}

float Sphere::get_hits_distance(Ray ray) const
{
    Ray tmpRay = ray;
    tmpRay.origin -= _center;

    float a = tmpRay.direction.length2();
    float b = 2 * dot(tmpRay.direction, tmpRay.origin);
    float c = tmpRay.origin.length2() - sqr(_radius);

    float discrminant = sqr(b) - 4 * a * c;

    float t0 = (-b - sqrt(discrminant)) / (2 * a);
    float t1 = (-b + sqrt(discrminant)) / (2 * a);
    float t = std::min(t0, t1);

    return t;
}

Point3D Sphere::get_hits_point(Ray ray) const
{
    Ray tmpRay = ray;
    tmpRay.origin -= _center;

    float a = tmpRay.direction.length2();
    float b = 2 * dot(tmpRay.direction, tmpRay.origin);
    float c = tmpRay.origin.length2() - sqr(_radius);

    float discrminant = sqr(b) - 4 * a * c;

    float t0 = (-b - sqrt(discrminant)) / (2 * a);
    float t1 = (-b + sqrt(discrminant)) / (2 * a);
    float t = std::min(t0, t1);

    return vector_to_point(ray.origin + ray.direction * t);
}

int Sphere::get_material() const
{
    return _index_material;
}

Vector3D Sphere::get_normal(Point3D &intersection_point) const
{
    Vector3D tmp = intersection_point - _center;
    return tmp;
}
