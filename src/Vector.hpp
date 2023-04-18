#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <cmath>
#include <iostream>

namespace Math {
    class Vector3D {
    public:
        double x, y, z;

        Vector3D() = default;
        Vector3D(double x, double y, double z) : x(x), y(y), z(z) {}
        Vector3D(const Vector3D& other) = default;
        Vector3D(Vector3D&& other) = default;
        Vector3D& operator=(const Vector3D& other) = default;
        Vector3D& operator=(Vector3D&& other) = default;

        double length() const {
            return std::sqrt(x * x + y * y + z * z);
        }

        double dot(const Vector3D& other) const {
            return x * other.x + y * other.y + z * other.z;
        }

        Vector3D operator+(const Vector3D& other) const {
            return Vector3D(x + other.x, y + other.y, z + other.z);
        }
        Vector3D& operator+=(const Vector3D& other) {
            x += other.x;
            y += other.y;
            z += other.z;
            return *this;
        }
        Vector3D operator-(const Vector3D& other) const {
            return Vector3D(x - other.x, y - other.y, z - other.z);
        }
        Vector3D& operator-=(const Vector3D& other) {
            x -= other.x;
            y -= other.y;
            z -= other.z;
            return *this;
        }
        Vector3D operator*(double scalar) const {
            return Vector3D(x * scalar, y * scalar, z * scalar);
        }
        Vector3D& operator*=(double scalar) {
            x *= scalar;
            y *= scalar;
            z *= scalar;
            return *this;
        }
        Vector3D operator/(double scalar) const {
            return Vector3D(x / scalar, y / scalar, z / scalar);
        }
        Vector3D& operator/=(double scalar) {
            x /= scalar;
            y /= scalar;
            z /= scalar;
            return *this;
        }
        void print() const {
            std::cout << "(" << x << ", " << y << ", " << z << ")\n";
        }
    };

    class Point3D {
    public:
        double x, y, z;

        Point3D() = default;
        Point3D(double x, double y, double z) : x(x), y(y), z(z) {}
        Point3D(const Point3D& other) = default;
        Point3D(Point3D&& other) = default;
        Point3D& operator=(const Point3D& other) = default;
        Point3D& operator=(Point3D&& other) = default;

        Point3D operator+(const Vector3D& vector) const {
            return Point3D(x + vector.x, y + vector.y, z + vector.z);
        }
        void print() const {
            std::cout << "(" << x << ", " << y << ", " << z << ")\n";
        }
    };

    class Ray {
    public:
        Math::Point3D origin;
        Math::Vector3D direction;

        Ray() = default;
        Ray(const Math::Point3D& origin, const Math::Vector3D& direction)
                : origin(origin), direction(direction) {}
        Ray(const Ray&) = default;
        Ray(Ray&&) noexcept = default;
        Ray& operator=(const Ray&) = default;
        Ray& operator=(Ray&&) noexcept = default;
    };
}

#endif // !VECTOR_HPP