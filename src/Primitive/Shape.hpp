//
// Created by victor on 4/24/23.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PRIMITIVES_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PRIMITIVES_HPP

#include <SFML/Graphics.hpp>
#include "../Interface/IPrimitives.hpp"
#include "../Core/Vector3D.hpp"
#include "../Core/Color.hpp"

class Plane : public IPrimitive {
    public:
        Plane(Point3D origin, Vector3D normal, Color color);
        ~Plane() = default;
        Point3D position;
        Vector3D normal;
        Color color;

        bool hits(Ray ray) const override;
        float get_hits_distance(Ray ray) const override;
        Point3D get_hits_point(Ray ray) const override;

        Vector3D get_normal(Point3D& intersection_point) const override;
        Color get_color() const override;
protected:
    private:
};

class Sphere : public IPrimitive {
    public:
        Sphere(Point3D center, float radius, Color color);
        ~Sphere() = default;
        Point3D center;
        float radius;
        Color color;

        bool hits(Ray ray) const override;
        float get_hits_distance(Ray ray) const override;
        Point3D get_hits_point(Ray ray) const override;

        Vector3D get_normal(Point3D& intersection_point) const override;
        Color get_color() const override;
protected:
    private:
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PRIMITIVES_HPP
