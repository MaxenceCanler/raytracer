//
// Created by victo on 27/04/2023.
//

#include "PhongColor.hpp"

Point3D closestPointToOrigin(const Point3D& point1, const Point3D& point2, const Point3D& origine) {
    Vector3D translated_point1 = point1 - origine;
    Vector3D translated_point2 = point2 - origine;

    double distance1 = translated_point1.length();
    double distance2 = translated_point2.length();

    return distance1 < distance2 ? point1 : point2;
}

Color compute_color(std::vector<std::shared_ptr<IPrimitive>> primitives,
                                         std::vector<std::shared_ptr<ILight>> &lights,
                                        std::vector<Material> materials,
                                        Intersection intersection) {
    Color diffuseContribution;
    Color specularContribution;
    Color combinedLighting;
    Color newColor;
    Color baseColor = materials[primitives[intersection.index]->get_material()]._color;
    for (int i = 0; i < lights.size(); i++) {
        Point3D tmp = intersection.point;
        Ray shadowRay(tmp, -lights[i]->get_direction(tmp));
        Intersection intersectionShadow(shadowRay, primitives);
        if (intersectionShadow.index >= 0 && closestPointToOrigin(lights[i]->get_position(), intersectionShadow.point, tmp) == intersectionShadow.point) {
            newColor += baseColor * lights[i]->get_ambiant_contribution() / 255;
        } else {
            diffuseContribution = lights[i]->get_diffuse_contribution(tmp, primitives[intersection.index]->get_normal(tmp),
                                                                      -(lights[i]->get_direction(tmp)));
            specularContribution = lights[i]->get_specular_contribution(tmp, -(intersection.ray.direction), primitives[intersection.index]->get_normal(tmp),
                                                                        -(lights[i]->get_direction(tmp)), 10);
            combinedLighting = lights[i]->get_ambiant_contribution() + diffuseContribution;
            newColor += baseColor  * combinedLighting / 255 + (specularContribution * materials[primitives[intersection.index]->get_material()].reflectance);
        }
        newColor.clamp();
    }
    return newColor;
}