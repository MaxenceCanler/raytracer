//
// Created by victo on 25/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_INTERSECTION_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_INTERSECTION_HPP

#include "RayTracer.hpp"
#include "../Interface/IPrimitives.hpp"
#include "Vector3D.hpp"
#include "Color.hpp"
#include <memory>
#include <vector>

class Intersection {
public:
    Ray ray;
    std::vector<std::shared_ptr<IPrimitive>> primitives;
    bool does_rayon_intersect(Ray r) const;


    Intersection(Ray ray, std::vector<std::shared_ptr<IPrimitive>> primitives);
    ~Intersection() = default;

    int get_index_closer_primitive() const;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_INTERSECTION_HPP
