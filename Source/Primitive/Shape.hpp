//
// Created by victor on 4/24/23.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PRIMITIVES_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PRIMITIVES_HPP

#include "IPrimitives.hpp"

class Plane : public IPrimitive {
    public:
        Plane(Point3D origin, Vector3D normal, int index_material);
        ~Plane() = default;

        virtual bool hits(Ray ray) const override;
        virtual float get_hits_distance(Ray ray) const override;
        virtual Point3D get_hits_point(Ray ray) const override;

        virtual Vector3D get_normal(Point3D& intersection_point) const override;
        virtual int get_material() const override;
    protected:
    private:
        Point3D _position;
        Vector3D _normal;
        int _index_material;
};

class Sphere : public IPrimitive {
    public:
        Sphere(Point3D center, float radius, int index_material);
        ~Sphere() = default;
        virtual bool hits(Ray ray) const override;
        
        virtual float get_hits_distance(Ray ray) const override;
        virtual Point3D get_hits_point(Ray ray) const override;

        virtual Vector3D get_normal(Point3D& intersection_point) const override;
        virtual int get_material() const override;
protected:
    private:
        Point3D _center;
        float _radius;
        int _index_material;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PRIMITIVES_HPP
