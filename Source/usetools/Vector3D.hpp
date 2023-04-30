/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Vector3D
*/

#ifndef Vector3D_HPP_
    #define Vector3D_HPP_
    #ifndef PI
        #define PI 3.1415926f
    #endif
    #include <iostream>
    #include <cmath>

inline float sqr(float n)
{
	return n * n;
}

struct Vector3D
{
	float x, y, z;

	Vector3D();
	Vector3D(const Vector3D& v);
	Vector3D(float x, float y, float z);
	Vector3D(float f);

	~Vector3D() = default;

    inline float length2() {
        return x * x + y * y + z * z;
    }
    inline float length() {
        return sqrt(length2());
    }

	float normalize();
	Vector3D normalized() const;

    friend bool operator==(const Vector3D& p1, const Vector3D& p2) {
        return p1.x == p2.x && p1.y == p2.y && p1.z == p2.z;
    }

    friend bool operator!=(const Vector3D& p1, const Vector3D& p2) {
        return !(p1 == p2);
    }
	Vector3D& operator =(const Vector3D& v);
	Vector3D& operator +=(const Vector3D& v);
	Vector3D& operator -=(const Vector3D& v);
	Vector3D& operator *=(float f);
	Vector3D& operator /=(float f);
	Vector3D operator -() const;
};

class Point3D : public Vector3D {
    public:
        using Vector3D::Vector3D;
    protected:
    private:
};

float dot(const Vector3D &v1, const Vector3D &v2);
Vector3D cross(const Vector3D &v1, const Vector3D &v2);
Vector3D reflect(const Vector3D &v1, const Vector3D &v2);


inline Vector3D operator +(const Vector3D& v1, const Vector3D& v2)
{
	return Vector3D(v1.x + v2.x,
		v1.y + v2.y,
		v1.z + v2.z);
}

inline Vector3D operator -(const Vector3D& v1, const Vector3D& v2)
{
	return Vector3D(v1.x - v2.x,
		v1.y - v2.y,
		v1.z - v2.z);
}

inline Vector3D operator *(const Vector3D& v1, const Vector3D& v2)
{
	return Vector3D(v1.x * v2.x,
		v1.y * v2.y,
		v1.z * v2.z);
}

inline Vector3D operator *(const Vector3D& v, float f)
{
	return Vector3D(v.x * f,
		v.y * f,
		v.z * f);
}

inline Vector3D operator *(float f, const Vector3D& v)
{
	return Vector3D(f * v.x,
		f * v.y,
		f * v.z);
}

inline Vector3D operator /(const Vector3D& v1, const Vector3D& v2)
{
	return Vector3D(v1.x / v2.x,
		v1.y / v2.y,
		v1.z / v2.z);
}

inline Vector3D operator /(const Vector3D& v, float f)
{
	return Vector3D(v.x / f,
		v.y / f,
		v.z / f);
}

inline Vector3D operator /(float f, const Vector3D& v)
{
	return Vector3D(f / v.x,
		f / v.y,
		f / v.z);
}

Point3D vector_to_point(const Vector3D &v);
Vector3D point_to_vector(const Point3D &p);

std::ostream& operator<<(std::ostream& os, const Vector3D& v);

#endif /* !Vector3D_HPP_ */
