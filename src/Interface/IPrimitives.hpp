//
// Created by victor on 4/24/23.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_IPRIMITIVES_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_IPRIMITIVES_HPP

#include "../Core/RayTracer.hpp"
#include "../Core/Vector3D.hpp"
#include "../Core/Color.hpp"

class IPrimitive {
    public:
        virtual ~IPrimitive() = default;

        virtual bool hits(Ray ray) const = 0;
        virtual float get_hits_distance(Ray ray) const = 0;
        virtual Point3D get_hits_point(Ray ray) const = 0;

        virtual Color get_color() const = 0;
        virtual Vector3D get_normal(Point3D& intersection_point) const = 0;
//        virtual const Material& get_material() const = 0;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_IPRIMITIVES_HPP
