//
// Created by victo on 25/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_DIRECTIONALLIGHT_HPP
    #define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_DIRECTIONALLIGHT_HPP

#include "ILight.hpp"

class DirectionalLight : public ALight {
    public:
        DirectionalLight(const Vector3D& direction, const Color& color, float intensity);

        virtual Point3D get_position() const override {
            return vector_to_point(_direction * RAY_T_MAX);
        }
        virtual Vector3D get_direction(const Vector3D& hit_point) const override;
        virtual Color get_ambiant_contribution() const override {
                return ambiantColor * ambiantIntensity;
            }
        virtual Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& lightDirection) const override;
        virtual Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& viewDirection, const Vector3D& normal, const Vector3D& lightDirection, float shininess) const override;
    private:
        Color _color;
        float _intensity;
        Vector3D _direction;
};

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_DIRECTIONALLIGHT_HPP
