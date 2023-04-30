//
// Created by victo on 26/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_MATERIAL_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_MATERIAL_HPP

#include "Color/Color.hpp"

class Material {
    public:
        Material() = default;
        Material(Color color, float roughness, float reflectance) : _color(color), roughness(roughness), reflectance(reflectance) {}
        ~Material() = default;

        Color _color;
        float roughness;
        float reflectance;
        float refractiveIndex;
        float transparency;
        Color absorptionColor;
    private:
    protected:
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_MATERIAL_HPP
