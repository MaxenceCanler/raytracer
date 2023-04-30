//
// Created by victo on 25/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_INTERSECTION_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_INTERSECTION_HPP

#include "Ray.hpp"
#include "../Primitive/IPrimitives.hpp"
#include "../Color/Color.hpp"
#include "Vector3D.hpp"
#include <memory>
#include <vector>

class Intersection {
    public:
        Intersection(Ray ray, std::vector<std::shared_ptr<IPrimitive>> primitives);
        ~Intersection() = default;
        Ray ray;
        int index;
        float t;
        Point3D point;
        Vector3D normal;
        Color color;
};

int get_index_closer_primitive(Ray &ray, std::vector<std::shared_ptr<IPrimitive>> primitives);
#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_INTERSECTION_HPP
