//
// Created by victor on 4/24/23.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_ILIGHT_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_ILIGHT_HPP

#include "../usetools/Vector3D.hpp"
#include "../usetools/Ray.hpp"
#include "../usetools/tools.hpp"
#include "../Color/Color.hpp"

class ILight {
public:
    virtual ~ILight() = default;

    virtual Point3D get_position() const = 0;
    virtual Vector3D get_direction(const Vector3D& hit_point) const = 0;
    virtual Color get_ambiant_contribution() const = 0;
    virtual Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction) const = 0;
    virtual Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction, const Vector3D& view_direction, float shininess) const = 0;
};

class ALight : public ILight {
    public:
        float ambiantIntensity = 0.2f;
        Color ambiantColor = Color(255, 255, 255);
        virtual ~ALight() = default;

        virtual Point3D get_position() const = 0;
        virtual Vector3D get_direction(const Vector3D& hit_point) const = 0;
        virtual Color get_ambiant_contribution() const = 0;
        virtual Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction) const = 0;
        virtual Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction, const Vector3D& view_direction, float shininess) const = 0;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_ILIGHT_HPP
