
//
// Created by victo on 26/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP

#include "IPrimitives.hpp"

class Cone : public IPrimitive {
public:
    Cone(const Point3D& tip_position, const Vector3D& axis , float radius, float height, const int index_material);
    ~Cone() override = default;
    enum IntersectionType { NONE, CURVED_SURFACE, BASE } intersection_type_;

    bool hits(Ray ray) const override;
    float get_hits_distance(Ray ray) const override;
    Point3D get_hits_point(Ray ray) const override;

    int get_material() const override;
    Vector3D get_normal(Point3D& intersection_point) const override;
private:
    Point3D _tip_position;
    Vector3D _axis;
    float _height;
    float _radius;
    int _index_material;
};


#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP