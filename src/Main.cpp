//
// Created by max on 4/18/23.
//

#include "Main.hpp"
#include "Vector.hpp"
#include "Raytracer.hpp"

int main() {
    // Create a sphere with center at (0, 0, 0) and radius 1
    RayTracer::Point3D center(0, 0, 0);
    double radius = 1;
    RayTracer::Sphere sphere(center, radius);

    // Create a ray with origin at (0, 0, -5) and direction (0, 0, 1)
    RayTracer::Point3D origin(0, 0, -5);
    RayTracer::Vector3D direction(0, 0, 1);
    RayTracer::Ray ray(origin, direction);

    // Check if the ray intersects the sphere
    bool hit = sphere.hits(ray);
    if (hit) {
        // The ray intersects the sphere
        // Do something...
    } else {
        // The ray does not intersect the sphere
        // Do something else...
    }

    return 0;
}