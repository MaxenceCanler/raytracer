//
// Created by victo on 26/04/2023.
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
    if (t < 0.0f)
        return false;
    return true;
}

float Cone::get_hits_distance(Ray ray) const
{
    Vector3D v = ray.origin - _tip_position;
    float tan_angle = atan2(_radius, _height);

    float cos_angle_squared = cos(tan_angle) * sqr(cos(tan_angle));
    float a = dot(ray.direction, _axis) * dot(ray.direction, _axis) - cos_angle_squared;
    float b = 2.0f * (dot(ray.direction, _axis) * dot(v, _axis) - dot(ray.direction, v) * cos_angle_squared);
    float c = dot(v, _axis) * dot(v, _axis) - dot(v, v) * cos_angle_squared;

    float discriminant = sqr(b) - 4.0f * a * c;

    if (discriminant < 0.0f)
        return -1.0f;

    float t0 = (-b - sqrt(discriminant)) / (2.0f * a);
    float t1 = (-b + sqrt(discriminant)) / (2.0f * a);
    float t = std::min(t0, t1);
    if (t <RAY_T_MIN || t > RAY_T_MAX )
        return -1.0f;

    float t_base = -1.0f;
    Vector3D base_normal = -_axis;
    float denom = dot(ray.direction, base_normal);

    if (fabs(denom) > 1e-6) {
        t_base = dot(_tip_position + (_axis * _height) - ray.origin, base_normal) / denom;
    }
    Vector3D tmp_axis = _axis;

    if (t_base > 0.0f && (t < 0.0f || t_base < t)) {
        Vector3D base_intersection = ray.origin + t_base * ray.direction;
        Vector3D base_to_intersection = base_intersection - (_tip_position + _height * _axis);
        float distance_to_axis = base_to_intersection.length2() - dot(base_to_intersection, _axis) * dot(_axis, base_to_intersection) / sqr(tmp_axis.length2());
        if (distance_to_axis <= _radius) {
            t = t_base;
        }
    }

    if (t < 0.0f) {
        return -1.0f;
    }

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
        Vector3D normal = vector_point * dot(vector_point, _axis) / dot(vector_point, vector_point) - _axis;
        normal.normalize();
        return normal;
    }
}