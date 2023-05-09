//
// Created by victo on 26/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP

#include "IPrimitives.hpp"
#include "../usetools/Vector3D.hpp"
#include "../usetools/Ray.hpp"

class Cone : public IPrimitive {
public:
    Cone(const Point3D& apex, const Vector3D& axis, float angle, int material);
    virtual ~Cone() = default;

    virtual bool hits(Ray ray) const override;
    virtual float get_hits_distance(Ray ray) const override;
    virtual Point3D get_hits_point(Ray ray) const override;

    virtual Vector3D get_normal(Point3D& intersection_point) const override;
    virtual int get_material() const override;

private:
    Point3D apex_;
    Vector3D axis_;
    float angle_;
    int material_;

    bool intersect(const Ray& ray, float& distance) const;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONE_HPP