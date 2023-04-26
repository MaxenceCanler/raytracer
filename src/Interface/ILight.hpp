//
// Created by victor on 4/24/23.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_ILIGHT_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_ILIGHT_HPP

#include "../Core/Vector3D.hpp"
#include <SFML/Graphics.hpp>
#include "../Core/Color.hpp"

class ILight {
public:
    virtual ~ILight() = default;

    virtual Vector3D get_direction(const Vector3D& hit_point) const = 0;
    virtual Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction) const = 0;
    virtual Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction, const Vector3D& view_direction, float shininess) const = 0;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_ILIGHT_HPP
