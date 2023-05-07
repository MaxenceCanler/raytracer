//
// Created by victor on 26/04/2023.
//

#include "Cone.hpp"
#include <cmath>

Cone::Cone(const Point3D& tip_position, const Vector3D& axis, float radius, float height, const int index_material) :
        _tip_position(tip_position),
        _axis(axis),
        _radius(radius),
        _height(height),
        _index_material(index_material)
{
    _axis.normalize();
}

bool Cone::hits(Ray ray) const
{
    float t = get_hits_distance(ray);
    return t >= RAY_T_MIN && t <= RAY_T_MAX;
}

float Cone::get_hits_distance(Ray ray) const
{
    Vector3D v = ray.origin - _tip_position;
    float tan_angle = atan2(_radius, _height);
    float cos_angle_squared = std::pow(cos(tan_angle), 2);

    float a = dot(ray.direction, _axis) * dot(ray.direction, _axis) - cos_angle_squared;
    float b = 2.0f * (dot(ray.direction, _axis) * dot(v, _axis) - dot(ray.direction, v) * cos_angle_squared);
    float c = dot(v, _axis) * dot(v, _axis) - dot(v, v) * cos_angle_squared;

    float discriminant = std::pow(b, 2) - 4.0f * a * c;

    if (discriminant < 0.0f)
        return -1.0f;

    float t0 = (-b - sqrt(discriminant)) / (2.0f * a);
    float t1 = (-b + sqrt(discriminant)) / (2.0f * a);
    float t = std::min(t0, t1);

    if (t < RAY_T_MIN || t > RAY_T_MAX)
        return -1.0f;

    Vector3D vector_point = ray.origin + t * ray.direction - _tip_position;
    float h = dot(vector_point, _axis);

    if (h < 0.0f || h > _height)
        return -1.0f;

    return t;
}

Point3D Cone::get_hits_point(Ray ray) const
{
    float t = get_hits_distance(ray);
    return vector_to_point(ray.origin + (ray.direction * t));
}

int Cone::get_material() const
{
    return _index_material;
}

Vector3D Cone::get_normal(Point3D& intersection_point) const
{
    Vector3D vector_point = intersection_point - _tip_position;
    float h = dot(vector_point, _axis);

    if (fabs(h - _height) < 1e-6) {
        return -_axis;
    } else {
        Vector3D normal = vector_point - _axis * (h / _height);
        normal.normalize();
        return normal;
    }
}
