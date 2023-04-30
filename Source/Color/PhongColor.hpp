//
// Created by victo on 27/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PHONGCOLOR_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PHONGCOLOR_HPP

#include "../Primitive/IPrimitives.hpp"
#include "../Light/ILight.hpp"
#include "../Material.hpp"
#include "../usetools/Intersection.hpp"
#include "Color.hpp"
#include <memory>
#include <vector>

Color compute_color(std::vector<std::shared_ptr<IPrimitive>> primitives,
                    std::vector<std::shared_ptr<ILight>> &lights,
                    std::vector<Material> materials,
                    Intersection intersection);

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_PHONGCOLOR_HPP
