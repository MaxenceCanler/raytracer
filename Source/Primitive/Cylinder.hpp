//
// Created by victo on 27/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CYLINDER_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CYLINDER_HPP

#include "IPrimitives.hpp"

class Cylinder : public IPrimitive {
public:
    Cylinder(const Point3D& center, const Vector3D& axis, float radius, float height, const int index_material);

    bool hits(Ray ray) const override;
    float get_hits_distance(Ray ray) const override;
    Point3D get_hits_point(Ray ray) const override;

    int get_material() const override;
    Vector3D get_normal(Point3D& intersection_point) const override;

private:
    Point3D _center;
    float _radius;
    float _height;
    Vector3D _axis;
    int _index_material;
};


#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CYLINDER_HPP
