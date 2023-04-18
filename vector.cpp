#include "vector.hpp"

Vector3d::Vector3d()
{
    _x = 0;
    _y = 0;
    _z = 0;
}

Vector3d::Vector3d(double x, double y, double z)
{
    _x = x;
    _y = y;
    _z = z;
}

Vector3d::Vector3d(const Vector3d& other) : _x(other._x), _y(other._y), _z(other._z)
{
}

Vector3d::Vector3d(Vector3d&& other) noexcept : _x(other._x), _y(other._y), _z(other._z)
{
    other._x = 0;
    other._y = 0;
    other._z = 0;
}

double Vector3d::length()
{
    double len = std::sqrt(_x * _x + _y * _y + _z * _z);
    return len;
}

Vector3d Vector3d::operator+(const Vector3d& other)
{
    return Vector3d(_x + other._x, _y + other._y, _z + other._z);
}

Vector3d Vector3d::operator+=(const Vector3d& other)
{
    _x += other._x;
    _y += other._y;
    _z += other._z;
    return *this;
}

Vector3d Vector3d::operator-(const Vector3d& other)
{
    return Vector3d(_x - other._x, _y - other._y, _z - other._z);
}

Vector3d Vector3d::operator-=(const Vector3d& other)
{
    _x -= other._x;
    _y -= other._y;
    _z -= other._z;
    return *this;
}

Vector3d Vector3d::operator*(const Vector3d& other)
{
    return Vector3d(_x * other._x, _y * other._y, _z * other._z);
}

Vector3d Vector3d::operator*=(const Vector3d& other)
{
    _x *= other._x;
    _y *= other._y;
    _z *= other._z;
    return *this;
}

Vector3d Vector3d::operator/(const Vector3d& other)
{
    return Vector3d(_x / other._x, _y / other._y, _z / other._z);
}

Vector3d Vector3d::operator/=(const Vector3d& other)
{
    _x /= other._x;
    _y /= other._y;
    _z /= other._z;
    return *this;
}

Vector3d Vector3d::operator*(double scalar)
{
    return Vector3d(_x * scalar, _y * scalar, _z * scalar);
}

Vector3d Vector3d::operator*=(double scalar)
{
    _x *= scalar;
    _y *= scalar;
    _z *= scalar;
    return *this;
}

Vector3d Vector3d::operator/(double scalar)
{
    return Vector3d(_x / scalar, _y / scalar, _z / scalar);
}

Vector3d Vector3d::operator/=(double scalar)
{
    _x /= scalar;
    _y /= scalar;
    _z /= scalar;
    return *this;
}

double Vector3d::dot(const Vector3d& other)
{
    double res = _x * other._x + _y * other._y + _z * other._z;
    return res;
}
