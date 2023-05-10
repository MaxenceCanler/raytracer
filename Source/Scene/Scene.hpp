/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Scene
*/

#ifndef SCENE_HPP_
    #define SCENE_HPP_
    #include <vector>
    #include <memory>
    #include <fstream>
    #include <iostream>
    #include "../usetools/tools.hpp"
    #include "../usetools/Vector3D.hpp"
    #include "../Scene/Camera.hpp"
    #include "../Primitive/Shape.hpp"
    #include "../Primitive/Cylinder.hpp"
    #include "../Primitive/Cone.hpp"
    #include "../Light/DirectionalLight.hpp"
    #include "../Light/PointLight.hpp"
    #include "../Light/ConeLight.hpp"
    #include "../Color/Color.hpp"
    #include "../Color/PhongColor.hpp"
    #include "../Material.hpp"
    #include "../RenderParametre.hpp"
    #include <SFML/Graphics.hpp>

class Scene {
public:
    RenderParametre renderParametre;
    Camera camera;
    int mode;

    std::vector<Material> materials;
    std::vector<std::shared_ptr<IPrimitive>> primitives;
    std::vector<std::shared_ptr<ILight>> lights;

    Scene(RenderParametre renderParametre, Camera camera_, int mode_) : renderParametre(renderParametre), camera(camera_), mode(mode_) {

    }
    ~Scene() = default;

    Color rayGen(int x, int y, int *ray_touches);

    void add_material(Material material) {
        materials.push_back(material);
    }

    void add_primitive(std::shared_ptr<IPrimitive> primitive) {
        primitives.push_back((primitive));
    }

    void add_light(std::shared_ptr<ILight> light){
        lights.push_back((light));
    }

    sf::Image render_must();
    sf::Image render_could();
};

#endif /* !SCENE_HPP_ */
