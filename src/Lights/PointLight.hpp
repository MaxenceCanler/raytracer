//
// Created by victo on 26/04/2023.
//

// PointLight.hpp

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_POINTLIGHT_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_POINTLIGHT_HPP

#include "../Interface/ILight.hpp"
#include "../Core/Vector3D.hpp"
#include "../Core/Color.hpp"

class PointLight : public ILight {
public:
    Point3D position;
    Color color;
    float intensity;
    float constant_attenuation;
    float linear_attenuation;
    float quadratic_attenuation;

    PointLight(const Point3D& position, const Color& color, float intensity, float constant_attenuation, float linear_attenuation, float quadratic_attenuation);

    Vector3D get_direction(const Vector3D& hit_point) const override;
    Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& lightDirection) const override;
    Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& viewDirection, const Vector3D& normal, const Vector3D& lightDirection, float shininess) const override;
};

#endif // B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_POINTLIGHT_HPP
