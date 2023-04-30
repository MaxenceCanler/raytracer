/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Camera
*/

#ifndef Camera_HPP_
    #define Camera_HPP_
#include "../usetools/Vector2D.hpp"
#include "../usetools/Vector3D.hpp"
#include "../usetools/Ray.hpp"

class Camera {
    public:
        Camera(Point3D origin, Point3D target, Vector3D upguide, float fov, float aspectRatio);
        ~Camera() = default;
        Point3D origin;
        Vector3D forward;
        Vector3D right;
        Vector3D up;

        float h, w;
        Ray makeRay(Vector2D point) const;

    protected:
    private:
};

#endif /* !Camera_HPP_ */