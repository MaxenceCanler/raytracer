/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Scene
*/

#ifndef SCENE_HPP_
    #define SCENE_HPP_
    #include <SFML/Graphics.hpp>
    #include <vector>
    #include <memory>
    #include "../Interface/ILight.hpp"
    #include "Vector2D.hpp"
    #include "Vector3D.hpp"
    #include "RayTracer.hpp"
    #include "../Primitive/Shape.hpp"
    #include "../Camera/Camera.hpp"
    #include "../Interface/IPrimitives.hpp"
    #include "Color.hpp"
    #include "Intersection.hpp"

class Scene {
public:
    int width;
    int height;
    Camera camera;
    std::vector<std::shared_ptr<IPrimitive>> primitives;
    std::vector<std::shared_ptr<ILight>> lights;
    float ambientLightIntensity;
    Color ambientLightColor;

    Scene(int width_, int height_, Camera camera_, float ambientLightIntensity_, Color ambientLightColor_) :
            width(width_),
            height(height_),
            camera(camera_),
            ambientLightIntensity(ambientLightIntensity_),
            ambientLightColor(ambientLightColor_) {
    }
    ~Scene() = default;

    void add_primitive(std::shared_ptr<IPrimitive> primitive);
    void add_light(std::shared_ptr<ILight> light);
    sf::Image render();
};

#endif /* !SCENE_HPP_ */
