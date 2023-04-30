//
// Created by victo on 27/04/2023.
//

#include "Cylinder.hpp"

Cylinder::Cylinder(const Point3D &center, const Vector3D &axis, float radius, float height, const int index_material)
        : _center(center), _radius(radius), _height(height), _axis(axis), _index_material(index_material)
{
    _axis.normalize();
}


bool Cylinder::hits(Ray ray) const {
    float hits_distance = get_hits_distance(ray);
    return hits_distance >= 0;
}

float Cylinder::get_hits_distance(Ray ray) const {
    Vector3D CO = ray.origin - _center;
    Vector3D V = ray.direction - _axis * dot(ray.direction, _axis);
    Vector3D W = CO - _axis * dot(CO, _axis);

    float a = dot(V, V);
    float b = 2 * dot(V, W);
    float c = dot(W, W) - _radius * _radius;

    float discriminant = b * b - 4.0f * a * c;

    if (discriminant < 0.0f) {
        return -1.0f;
    }

    float t1 = (-b - sqrt(discriminant)) / (2 * a);
    float t2 = (-b + sqrt(discriminant)) / (2 * a);

    float t = (t1 < t2) ? t1 : t2;

    Point3D intersection_point = vector_to_point(ray.origin + (ray.direction * t));
    Vector3D cylinder_projection = intersection_point - _center;
    float height_projection = dot(cylinder_projection, _axis);

    if (height_projection < 0.0f || height_projection > _height) {
        return -1.0f;
    }
    float t_caps[2] = {-1.0f, -1.0f};
    Point3D tmp = vector_to_point(_center + (_axis * _height));
    Vector3D cap_normals[2] = {-_axis, _axis};
    Point3D cap_centers[2] = {_center, tmp};
    for (int i = 0; i < 2; i++) {
        float denom = dot(ray.direction, cap_normals[i]);
        if (fabs(denom) > 1e-6) {
            t_caps[i] = dot(cap_centers[i] - ray.origin, cap_normals[i]) / denom;
            Point3D intersection_point = vector_to_point(ray.origin + t_caps[i] * ray.direction);
            float distance_to_center = (_center - intersection_point).length2();
            if (distance_to_center <= _radius) {
                if (t < 0.0f || t_caps[i] < t) {
                    t = t_caps[i];
                }
            }
        }
    }

    return t;
}

Point3D Cylinder::get_hits_point(Ray ray) const {
    float hits_distance = get_hits_distance(ray);
    return vector_to_point(ray.origin + ray.direction * hits_distance);
}

int Cylinder::get_material() const {
    return _index_material;
}

Vector3D Cylinder::get_normal(Point3D& intersection_point) const {
    Vector3D CO = intersection_point - _center;
    Vector3D normal = CO - _axis * dot(CO, _axis);
    normal.normalize();
    return normal;
}