/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** main
*/
#define WIDTH 1920
#define HEIGHT 1080
#define AMBIANTCONTRIBUTION Color(255.0f, 255.0f, 255.0f) * 0.2f
#include <fstream>
#include <iostream>
#include "usetools/Vector3D.hpp"
#include "Scene/Camera.hpp"
#include "Scene/Scene.hpp"
#include "Primitive/Shape.hpp"
#include "Primitive/Cylinder.hpp"
#include "Primitive/Cone.hpp"
#include "Light/DirectionalLight.hpp"
#include "Light/PointLight.hpp"
#include "Light/ConeLight.hpp"
#include "Color/Color.hpp"
#include "Color/PhongColor.hpp"
#include "Material.hpp"
#include "RenderParametre.hpp"
#include <SFML/Graphics.hpp>

void saveToPPM(const sf::Image &image, const std::string &filename) {
    std::ofstream outFile(filename, std::ios::binary);
    if (!outFile) {
        std::cerr << "Error: Unable to open output file." << std::endl;
        return;
    }

    unsigned int width = image.getSize().x;
    unsigned int height = image.getSize().y;

    outFile << "P6\n" << width << " " << height << "\n255\n";

    for (unsigned int y = 0; y < height; y++) {
        for (unsigned int x = 0; x < width; x++) {
            sf::Color color = image.getPixel(x, y);
            outFile.write(reinterpret_cast<const char *>(&color.r), 1);
            outFile.write(reinterpret_cast<const char *>(&color.g), 1);
            outFile.write(reinterpret_cast<const char *>(&color.b), 1);
        }
    }
    outFile.close();
}

int main(int ac, char **av)
{
    Scene scene(RenderParametre(WIDTH, HEIGHT, 4, 1),
                Camera(Point3D(-9.0F, 1.0F, 0.0F), Point3D(0.0f, 1.0f, 0.0f), Vector3D(0.0F, 1.0F, 0.0F), 70, static_cast<float>(WIDTH) / static_cast<float>(HEIGHT)));
    /*PLANE*/
    /* 0 ground */ scene.add_material(Material(Color(128, 128, 128), 0.8f, 0.0f));
    /* 1 */ scene.add_material(Material(Color(255, 255, 255), 1.0f, 0.0f));
//    /* 2 */ scene.add_material(Material(Color(0, 0, 0), 0.9f, 0.1f));
    /*SPHERE*/
    /* 3 */ scene.add_material(Material(Color(0, 255, 0), 1.0f, 1.0f));
    /* 4 */ scene.add_material(Material(Color(255, 0, 255), 0.0f, 1.0f));

    scene.add_primitive(std::make_shared<Plane>(Point3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 1.0f, 0.0f), 0));
    scene.add_primitive(std::make_shared<Plane>(Point3D(0.0f, 10.0f, 0.0f), Vector3D(0.0f, -1.0f, 0.0f), 1));
    scene.add_primitive(std::make_shared<Plane>(Point3D(10.0f, 0.0f, 0.0f), Vector3D(-1.0f, 0.0f, 0.0f), 1));
    scene.add_primitive(std::make_shared<Plane>(Point3D(-10.0f, 0.0f, 0.0f), Vector3D(1.0f, 0.0f, 0.0f), 1));
    scene.add_primitive(std::make_shared<Plane>(Point3D(0.0f, 0.0f, -10.0f), Vector3D(0.0f, 0.0f, 1.0f), 1));
    scene.add_primitive(std::make_shared<Plane>(Point3D(0.0f, 0.0f, 10.0f), Vector3D(0.0f, 0.0f, -1.0f), 1));
    scene.add_primitive(std::make_shared<Sphere>(Point3D(0.0f, 1.0f, 0.0f), 1.0f, 2));
    scene.add_primitive(std::make_shared<Sphere>(Point3D(0.0f, 2.0f, 2.0f), 1.0f, 3));
//    scene.add_primitive(std::make_shared<Sphere>(Point3D(-1.5f, 1.0f, 3.0f), 0.5f, Color(0, 255, 0)));
//    scene.add_primitive(std::make_shared<Cone>(Point3D(0.0f, 5.0f, 0.0f), Vector3D(-1.0f, -1.0f, 0.0f), 1.0f, 4, 0));
//    scene.add_primitive(std::make_shared<Cylinder>(Point3D(0.0f, 5.0f, 0.0f), Vector3D(1.0f, 0.0f, 0.0f), 1.0f, 3, 0));
//    scene.add_light(std::make_shared<DirectionalLight>(Vector3D(1.0f, -1.0f, -1.0f), Color(255, 255, 255), 0.5f));
//    scene.add_light(std::make_shared<PointLight>(Point3D(-5.0f, 5.0f, -5.0f), Color(255, 255, 255), 70.0f));
    scene.add_light(std::make_shared<PointLight>(Point3D(-5.0f, 5.0f, 0.0f), Color(255, 255, 255), 50.0f));
//    scene.add_light(std::make_shared<ConeLight>(Point3D(0.0f, 5.0f, 0.0f), Vector3D(1.0f, -1.0f, 1.0f), 20.0f,  35.0f, Color(255, 255, 255)));
//    scene.add_light(std::make_shared<ConeLight>(Point3D(-9.8f, 9.8f, 9.8f), Vector3D(1.0f, -1.0f, -1.0f), 200.0f,  10.0f, Color(255, 255, 255)));
    sf::Image image = scene.render();
    image.saveToFile("image/image4.png");
    saveToPPM(image, "image/image4.ppm");
}
