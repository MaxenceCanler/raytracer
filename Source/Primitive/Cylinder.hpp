//
// Created by victo on 27/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CYLINDER_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CYLINDER_HPP

#include "IPrimitives.hpp"

class Cylinder : public IPrimitive {
public:
    Cylinder(const Point3D& origin, const Vector3D& axis, float radius, int material)
            : origin_(origin), axis_(axis.normalized()), radius_(radius), material_(material) {}

    virtual ~Cylinder() = default;

    virtual bool hits(Ray ray) const override;
    virtual float get_hits_distance(Ray ray) const override;
    virtual Point3D get_hits_point(Ray ray) const override;

    virtual Vector3D get_normal(Point3D& intersection_point) const override;
    virtual int get_material() const override;

private:
    Point3D origin_;
    Vector3D axis_;
    float radius_;
    int material_;

    bool intersect(const Ray& ray, float& distance) const;
};


#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CYLINDER_HPP
