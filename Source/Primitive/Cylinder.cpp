//
// Created by victo on 27/04/2023.
//

#include "Cylinder.hpp"

bool Cylinder::hits(Ray ray) const {
    float distance;
    return intersect(ray, distance);
}

float Cylinder::get_hits_distance(Ray ray) const {
    float distance;
    if (intersect(ray, distance)) {
        return distance;
    }
    return -1.0f;
}

Point3D Cylinder::get_hits_point(Ray ray) const {
    float distance = get_hits_distance(ray);
    if (distance >= 0) {
        return vector_to_point(ray.origin + ray.direction * distance);
    }
    return Point3D();
}

Vector3D Cylinder::get_normal(Point3D& intersection_point) const {
    Vector3D v = intersection_point - origin_;
    float height = dot(v, axis_);
    Vector3D projected_point = origin_ + axis_ * height;
    Vector3D normal = (v - projected_point).normalized();
    return normal;
}

int Cylinder::get_material() const {
    return material_;
}

bool Cylinder::intersect(const Ray& ray, float& distance) const {
    Vector3D rc = ray.origin - origin_;
    Vector3D ortho_dir = ray.direction - axis_ * dot(ray.direction, axis_);
    Vector3D ortho_rc = rc - axis_ * dot(rc, axis_);

    float a = dot(ortho_dir, ortho_dir);
    float b = 2 * dot(ortho_dir, ortho_rc);
    float c = dot(ortho_rc, ortho_rc) - radius_ * radius_;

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
