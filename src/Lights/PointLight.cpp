//
// Created by victo on 26/04/2023.
//

#include "PointLight.hpp"

PointLight::PointLight(const Point3D& position, const Color& color, float intensity, float constant_attenuation, float linear_attenuation, float quadratic_attenuation)
        : position(position), color(color), intensity(intensity), constant_attenuation(constant_attenuation), linear_attenuation(linear_attenuation), quadratic_attenuation(quadratic_attenuation)
{
}

Vector3D PointLight::get_direction(const Vector3D& hit_point) const
{
    return (hit_point - position).normalized();
}


Color PointLight::get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& lightDirection) const
{
    float NdotL = std::max(0.0f, dot(normal, lightDirection));
    float distance = (hit_point - position).length2();
    float attenuation = constant_attenuation + linear_attenuation * distance + quadratic_attenuation * distance * distance;
    return color * intensity * NdotL / attenuation;
}

Color PointLight::get_specular_contribution(const Vector3D &hit_point, const Vector3D& viewDirection, const Vector3D& normal, const Vector3D& lightDirection, float shininess) const
{
    Vector3D reflectDirection = reflect(lightDirection, normal);
    float RdotV = std::max(0.0f, dot(reflectDirection, viewDirection));
    float specularFactor = std::pow(RdotV, shininess);
    float distance = (hit_point - position).length2();
    float attenuation = constant_attenuation + linear_attenuation * distance + quadratic_attenuation * distance * distance;
    return color * intensity * specularFactor / attenuation;
}