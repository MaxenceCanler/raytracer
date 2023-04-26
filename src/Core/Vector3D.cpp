/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Vector3D3D
*/

#include "Vector3D.hpp"

Vector3D::Vector3D()
{
    x = 0;
    y = 1;
    z = 0;
}

Vector3D::Vector3D(float a, float b, float c)
{
    x = a;
    y = b;
    z = c;
}

Vector3D::Vector3D(const Vector3D &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
}

Vector3D& Vector3D::operator =(const Vector3D& v)
{
	x = v.x;
	y = v.y;
	z = v.z;

	return *this;
}

Vector3D& Vector3D::operator +=(const Vector3D& v)
{
	x += v.x;
	y += v.y;
	z += v.z;
	return *this;
}

Vector3D& Vector3D::operator -=(const Vector3D& v)
{
	x -= v.x;
	y -= v.y;
	z -= v.z;
	return *this;
}

Vector3D& Vector3D::operator *=(float f)
{
	x *= f;
	y *= f;
	z *= f;
	return *this;
}

Vector3D& Vector3D::operator /=(float f)
{
	x /= f;
	y /= f;
	z /= f;
	return *this;
}

Vector3D Vector3D::operator -() const
{
	return Vector3D(-x, -y, -z);
}

float Vector3D::length2() {
    return sqr(x) + sqr(y) + sqr(z);
}

float Vector3D::length() {
    return sqrt(length2());
}

float Vector3D::normalize() {
	float l = length();

	*this /= l;

	return l;
}

Vector3D Vector3D::normalized() const {
    Vector3D result(*this);
    result.normalize();
    return result;
}

float dot(const Vector3D &v1, const Vector3D &v2) {
    return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

Vector3D cross(const Vector3D &v1, const Vector3D &v2) {
	return Vector3D(v1.y * v2.z - v1.z * v2.y,
		v1.z * v2.x - v1.x * v2.z,
		v1.x * v2.y - v1.y * v2.x);
}

Vector3D reflect(const Vector3D &lightDirection, const Vector3D &normal)
{
    Vector3D normalized_normal = normal.normalized();
    float dot_product = dot(lightDirection, normalized_normal);
    Vector3D tmp = 2.0F * dot_product * normalized_normal;
    return (2.0F * dot_product * normalized_normal) - lightDirection;
}

Point3D vector_to_point(const Vector3D &v) {
    return Point3D(v.x, v.y, v.z);
}

Vector3D point_to_vector(const Point3D &p) {
    return Vector3D(p.x, p.y, p.z);
}

std::ostream& operator<<(std::ostream& os, const Vector3D& v) {
    os << "x: "<< v.x << " y: " << v.y << " z: " << v.z;
    return os;
}
