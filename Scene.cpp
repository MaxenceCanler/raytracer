/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Scene
*/

#include "Scene.hpp"

void Scene::add_primitive(std::shared_ptr<IPrimitive> primitive)
{
    primitives.push_back((primitive));
}

void Scene::add_light(std::shared_ptr<ILight> light)
{
    lights.push_back((light));
}

sf::Image Scene::render()
{
    sf::Uint8* pixels = new sf::Uint8[width * height * 4];
    sf::Image image;
    image.create(width, height, pixels);
    Color ambientContribution = ambientLightColor * ambientLightIntensity;
    Color diffuseContribution;
    Color specularContribution;
    Color combinedLighting;
    Color newColor;


    for (int x = 0; x < width; x++) {
        for (int y = 0; y < height; y++) {
            Vector2D point((2.0f * x) / width - 1.0f, (-2.0f * y) / height + 1.0f);
            Ray ray = camera.makeRay(point);

            Intersection intersection(ray, primitives);
            int index = intersection.get_index_closer_primitive();
            if (index != -1) {
                for (int i = 0; i < lights.size(); i++) {
                    Point3D tmp = primitives[index]->get_hits_point(ray);
                    Ray shadow = Ray(tmp, -(lights[i]->get_direction(tmp)));
                    if (intersection.does_rayon_intersect(shadow)) {
                        newColor += primitives[index]->get_color() * ambientContribution / 255;
                    }
                    else {
                        diffuseContribution = lights[i]->get_diffuse_contribution(tmp, primitives[index]->get_normal(tmp),
                                                                                  -(lights[i]->get_direction(tmp)));
                        specularContribution = lights[i]->get_specular_contribution(tmp, -(ray.direction), primitives[index]->get_normal(tmp),
                                                                                    -(lights[i]->get_direction(tmp)), 10);
                        combinedLighting = ambientContribution + diffuseContribution;
                        combinedLighting.clamp();
                        newColor += primitives[index]->get_color() * combinedLighting / 255 + specularContribution;
                    }
                    newColor.clamp();
                }
                image.setPixel(x, y, sf::Color(newColor.r, newColor.g, newColor.b, 255));
            } else {
                image.setPixel(x, y, sf::Color(255, 255, 255, 255));
            }
            newColor = Color(0, 0, 0);
        }
    }
    return image;
}