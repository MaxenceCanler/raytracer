//
// Created by victo on 28/04/2023.
//

#include "ConeLight.hpp"

ConeLight::ConeLight(const Point3D& position, const Vector3D& direction, float intensity, float angle, const Color& color)
        : _position(position), _direction(direction.normalized()), _color(color), _intensity(intensity), _angle(angle), _constant_attenuation(1.0f), _linear_attenuation(0.09f), _quadratic_attenuation(0.032f){}

Vector3D ConeLight::get_direction(const Vector3D& hit_point) const {
    return (hit_point - _position).normalized();
}

Color ConeLight::get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction) const {
    float cos_theta = std::max(0.0f, dot(normal, light_direction));
    float cone_angle_rad = _angle * M_PI / 180.0f;
    float angle_between_cone_and_light = std::acos(dot(_direction, -light_direction));

    if (angle_between_cone_and_light > cone_angle_rad) {
        return Color(0, 0, 0); // No contribution if outside the cone angle
    }

    float distance = (hit_point - _position).length2();
    float attenuation = attenuation_calcul(distance);
    return _color * cos_theta * _intensity / attenuation;
}

Color ConeLight::get_specular_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& light_direction, const Vector3D& view_direction, float shininess) const {
    Vector3D halfway_vector = (light_direction + view_direction).normalized();
    float cos_alpha = std::max(0.0f, dot(normal, halfway_vector));

    float distance = (hit_point - _position).length2();
    float attenuation = attenuation_calcul(distance);
    return _color * std::pow(cos_alpha, shininess) * _intensity / attenuation;
}