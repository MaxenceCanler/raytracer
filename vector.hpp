#ifndef VECTOR_HPP
#define VECTOR_HPP

#include <cmath>

class Vector3d
{
    public:
        Vector3d();
        Vector3d(double x, double y, double z);
        Vector3d(const Vector3d& other);
        Vector3d(Vector3d&& other) noexcept;
        ~Vector3d();

        Vector3d& operator=(const Vector3d& other) {
            _x = other._x;
            _y = other._y;
            _z = other._z;
            return *this;
        }

        Vector3d& operator=(Vector3d&& other) noexcept {
            _x = other._x;
            _y = other._y;
            _z = other._z;
            other._x = 0;
            other._y = 0;
            other._z = 0;
            return *this;
        }

        Vector3d operator+(const Vector3d& other);
        Vector3d operator-(const Vector3d& other);
        Vector3d operator*(const Vector3d& other);
        Vector3d operator/(const Vector3d& other);
        Vector3d operator+=(const Vector3d& other);
        Vector3d operator-=(const Vector3d& other);
        Vector3d operator*=(const Vector3d& other);
        Vector3d operator/=(const Vector3d& other);
        Vector3d operator*(double scalar);
        Vector3d operator*=(double scalar);
        Vector3d operator/(double scalar);
        Vector3d operator/=(double scalar);

        double length();
        double dot(const Vector3d& other);

        double _x;
        double _y;
        double _z;
    private:
};

#endif // !VECTOR_HPP