//
// Created by max on 4/18/23.
//

#ifndef B_OOP_400_LIL_4_1_RAYTRACER_VALENTIN_GALLERAND_RAYTRACER_HPP
#define B_OOP_400_LIL_4_1_RAYTRACER_VALENTIN_GALLERAND_RAYTRACER_HPP

#include "Vector.hpp"

namespace raytracer {
    class Ray {
    public:
        Point3D origin;
        Vector3D direction;

        // Default constructor
        Ray() : origin(), direction() {}

        // Constructor taking origin and direction as parameters
        Ray(const Point3D& origin, const Vector3D& direction)
                : origin(origin), direction(direction) {}

        // Copy constructor
        Ray(const Ray& other)
                : origin(other.origin), direction(other.direction) {}

        // Move constructor
        Ray(Ray&& other)
                : origin(std::move(other.origin)), direction(std::move(other.direction)) {}

        // Copy assignment operator
        Ray& operator=(const Ray& other) {
            if (this != &other) {
                origin = other.origin;
                direction = other.direction;
            }
            return *this;
        }

        // Move assignment operator
        Ray& operator=(Ray&& other) {
            if (this != &other) {
                origin = std::move(other.origin);
                direction = std::move(other.direction);
            }
            return *this;
        }
    };

    class Sphere {
    public:
        Point3D center;
        double radius;

        Sphere(Point3D center_, double radius_) {
            center = center_;
            radius = radius_;
        }

        bool hits(RayTracer::Ray ray) {
            Vector3D oc = ray.origin - center;
            double a = ray.direction.dot(ray.direction);
            double b = 2 * oc.dot(ray.direction);
            double c = oc.dot(oc) - radius * radius;
            double discriminant = b * b - 4 * a * c;
            if (discriminant < 0) {
                return false;
            } else {
                return true;
            }
        }
    };

}

} // raytracer

#endif //B_OOP_400_LIL_4_1_RAYTRACER_VALENTIN_GALLERAND_RAYTRACER_HPP
