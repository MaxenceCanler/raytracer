//
// Created by victo on 28/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONELIGHT_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONELIGHT_HPP

#include "ILight.hpp"

class ConeLight : public ALight {
public:
    ConeLight(const Point3D& position, const Vector3D& direction, float intensity, float angle, const Color& color);

    virtual ~ConeLight() = default;

    virtual Point3D get_position() const override {
        return _position;
    }
    virtual Vector3D get_direction(const Vector3D& hit_point) const override;
    virtual Color get_ambiant_contribution() const override  {
        return ambiantColor * ambiantIntensity;
    }
    virtual Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction) const override;
    virtual Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction, const Vector3D& view_direction, float shininess) const override;

private:
    Point3D _position;
    Vector3D _direction;
    float _intensity;
    Color _color;
    float _angle;
    float _constant_attenuation;
    float _linear_attenuation;
    float _quadratic_attenuation;
};


#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_CONELIGHT_HPP
