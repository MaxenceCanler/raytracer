//
// Created by victo on 26/04/2023.
//

// PointLight.hpp

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_POINTLIGHT_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_POINTLIGHT_HPP

#include "ILight.hpp"

class PointLight : public ALight {
    public:
        PointLight(const Point3D& position, const Color& color, float intensity);

        virtual Point3D get_position() const override {
            return _position;
        }
        virtual Vector3D get_direction(const Vector3D& hit_point) const override;
        virtual Color get_ambiant_contribution() const override {
            return ambiantColor * ambiantIntensity;
        }
        virtual Color get_diffuse_contribution(const Vector3D &hit_point, const Vector3D& normal, const Vector3D& lightDirection) const override;
        virtual Color get_specular_contribution(const Vector3D &hit_point, const Vector3D& viewDirection, const Vector3D& normal, const Vector3D& lightDirection, float shininess) const override;
    private:
        float _intensity;
        Color _color;
        Point3D _position;
};

#endif // B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_POINTLIGHT_HPP
