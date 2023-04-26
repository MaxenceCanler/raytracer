//
// Created by victo on 25/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_DIRECTIONALLIGHT_HPP
    #define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_DIRECTIONALLIGHT_HPP

#include "../Interface/ILight.hpp"
#include "../Core/Vector3D.hpp"
#include "../Core/RayTracer.hpp"
#include <SFML/Graphics.hpp>

class DirectionalLight : public ILight {
    public:
        Vector3D direction;
        Color color;
        float intensity;

        DirectionalLight(const Vector3D& direction, const Color& color, float intensity);

        Vector3D get_direction(const Vector3D& hit_point) const override;
        Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& lightDirection) const override;
        Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& viewDirection, const Vector3D& normal, const Vector3D& lightDirection, float shininess) const override;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_DIRECTIONALLIGHT_HPP
