//
// Created by victor on 26/04/2023.
//

// Cone.cpp
#include "Cone.hpp"

Cone::Cone(const Point3D& apex, const Vector3D& axis, float angle, int material)
        : apex_(apex), axis_(axis.normalized()), angle_(angle), material_(material) {}

bool Cone::hits(Ray ray) const {
    float distance;
    return intersect(ray, distance);
}

float Cone::get_hits_distance(Ray ray) const {
    float distance;
    if (intersect(ray, distance)) {
        return distance;
    }
    return -1.0f;
}

Point3D Cone::get_hits_point(Ray ray) const {
    float distance = get_hits_distance(ray);
    if (distance >= 0) {
        return vector_to_point(ray.origin + ray.direction * distance);
    }
    return Point3D();
}

Vector3D Cone::get_normal(Point3D& intersection_point) const {
    Vector3D v = intersection_point - apex_;
    float height = dot(v, axis_);
    Vector3D projected_point = apex_ + axis_ * height;
    Vector3D normal = (v - projected_point).normalized();
    return normal;
}

int Cone::get_material() const {
    return material_;
}

bool Cone::intersect(const Ray& ray, float& distance) const {
    // Intersection logic for infinite cone
    float cos_angle_squared = cos(angle_) * cos(angle_);
    Vector3D v = ray.origin - apex_;
    float v_dot_axis = dot(v, axis_);
    float d_dot_axis = dot(ray.direction, axis_);

    float a = d_dot_axis * d_dot_axis - cos_angle_squared;
    float b = 2 * (d_dot_axis * v_dot_axis - dot(ray.direction, v) * cos_angle_squared);
    float c = v_dot_axis * v_dot_axis - v.length2() * cos_angle_squared;

    float discriminant = b * b - 4 * a * c;

    if (discriminant < 0) {
        return false;
    }

    float sqrt_discriminant = sqrt(discriminant);
    float t1 = (-b + sqrt_discriminant) / (2 * a);
    float t2 = (-b - sqrt_discriminant) / (2 * a);

    if (t1 < 0 && t2 < 0) {
        return false;
    }

    distance = (t1 < t2 && t1 >= 0) ? t1 : t2;
    return true;
}
