/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Camera
*/

#include "Camera.hpp"

Camera::Camera(Point3D origin, Point3D target, Vector3D upguide, float fov, float aspectRatio)
	: origin(origin)
{
	forward = (target - origin).normalized();
	right = cross(forward, upguide).normalized();
	up = cross(right, forward);

	float fov_radians = fov * (M_PI  / 180.0f);
	h = tan(fov_radians * 0.5f);
	w = h * aspectRatio;
}

Ray Camera::makeRay(Vector2D point) const
{
	Vector3D direction =
		forward + point.u * w * right + point.v * h * up;
	return Ray(origin, direction.normalized());
}
