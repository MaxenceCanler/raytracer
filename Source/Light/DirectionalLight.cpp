//
// Created by victo on 25/04/2023.
//

#include "DirectionalLight.hpp"

DirectionalLight::DirectionalLight(const Vector3D& direction, const Color& color, float intensity)
        : _direction(direction), _color(color), _intensity(intensity)
{
    this->_direction.normalize();
}

Vector3D DirectionalLight::get_direction(const Vector3D &hit_point) const
{
    return _direction;
}

Color DirectionalLight::get_diffuse_contribution(const Vector3D &hit_point, const Vector3D &normal, const Vector3D &lightDirection) const
{
    Vector3D nor = normal.normalized();
    float dot_product = std::max(0.0f, dot(nor, lightDirection));
    return _color * dot_product * _intensity;
}

Color DirectionalLight::get_specular_contribution(const Vector3D &hit_point, const Vector3D &viewDirection, const Vector3D &normal,
                                                      const Vector3D &lightDirection, float shininess) const
                                                      {
    Vector3D reflected = reflect(lightDirection, normal);
    float cos_angle = std::max(0.0f, dot(viewDirection, reflected));
    float specular_factor = std::pow(cos_angle, shininess);
    return _color * specular_factor * _intensity;
}
