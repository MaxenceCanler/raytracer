//
// Created by victo on 26/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP

#include "../Interface/IPrimitives.hpp"
#include "../Core/RayTracer.hpp"
#include "../Core/Vector3D.hpp"
#include "../Core/Color.hpp"
#include <SFML/Graphics.hpp>

class Cone : public IPrimitive {
public:
    Cone(Point3D position, Vector3D direction, float radius, float height, Color color);

    bool hits(Ray ray) const override;
    float get_hits_distance(Ray ray) const override;
    Point3D get_hits_point(Ray ray) const override;

    Color get_color() const override;
    Vector3D get_normal(Point3D& intersection_point) const override;

private:
    Point3D position;
    Vector3D direction;
    float radius;
    float height;
    Color color;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP
