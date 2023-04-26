/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** main
*/
#define WIDTH 3840
#define HEIGHT 2160
#include "Vector3D.hpp"
#include "../Camera/Camera.hpp"
#include "../Primitive/Shape.hpp"
#include "Scene.hpp"
#include "../Light/DirectionalLight.hpp"
#include "../Light/PointLight.hpp"
#include "Color.hpp"
#include <SFML/Graphics.hpp>
#include "../Parser/ConfigParser.hpp"

void print_config(char *str);

int main(int ac, char **av)
{
    Color ambientColor(255.0f, 0.0f, 255.0f);
    Color lightColor(255.0f, 0.0f, 255.0f);
    Scene scene(WIDTH, HEIGHT,
                Camera(Point3D(-8.0F, 1.0F, 0.0F), Point3D(0.0f, 1.0f, 0.0f), Vector3D(), 40, (float)WIDTH / (float)HEIGHT),
                0.2f,
                Color(255, 255, 255));
    scene.add_primitive(std::make_shared<Plane>(Point3D(0.0f, 0.0f, 0.0f), Vector3D(0.0f, 1.0f, 0.0f), Color(255, 255, 255)));
    scene.add_primitive(std::make_shared<Sphere>(Point3D(-3.0f, 1.0f, 1.0f), 1.0f, Color(255, 0, 255)));
    scene.add_primitive(std::make_shared<Sphere>(Point3D(-1.5f, 2.0f, 3.0f), 0.5f, Color(0, 255, 0)));
//    scene.add_light(std::make_shared<DirectionalLight>(Vector3D(1.0f, -1.0f, -1.0f), Color(255, 255, 255), 0.5f));
    scene.add_light(std::make_shared<PointLight>(Point3D(-5.0f, 5.0f, 0.0f), Color(255, 255, 255), 20.0f, 1.0f, 0.09f, 0.032));
    sf::Image image = scene.render();
    image.saveToFile("image1.png");
    if (ac == 2)
        print_config(av[1]);
    return 0;
}

void print_config(char *src)
{
    ConfigParser configParser;

    if (configParser.parseFile(src))
    {
        ConfigParser::Resolution resolution = configParser.getResolution();
        ConfigParser::Position position = configParser.getPosition();
        ConfigParser::Rotation rotation = configParser.getRotation();
        double fieldOfView = configParser.getFieldOfView();

        std::cout << "Resolution: " << resolution.width << "x" << resolution.height << std::endl;
        std::cout << "Position: (" << position.x << ", " << position.y << ", " << position.z << ")" << std::endl;
        std::cout << "Rotation: (" << rotation.x << ", " << rotation.y << ", " << rotation.z << ")" << std::endl;
        std::cout << "Field of View: " << fieldOfView << " degrees" << std::endl;
// Primitives information
        std::vector<ConfigParser::Sphere> spheres = configParser.getSpheres();
        std::cout << "Spheres: " << std::endl;
        for (const auto &sphere : spheres)
        {
            std::cout << "  x: " << sphere.position.x << ", y: " << sphere.position.y << ", z: " << sphere.position.z
                      << ", r: " << sphere.radius << ", color: (" << sphere.color.r << ", " << sphere.color.g
                      << ", " << sphere.color.b << ")" << std::endl;
        }

        std::vector<ConfigParser::Plane> planes = configParser.getPlanes();
        std::cout << "Planes: " << std::endl;
        for (const auto &plane : planes)
        {
            std::cout << "  axis: " << plane.axis << ", position: " << plane.position
                      << ", color: (" << plane.color.r << ", " << plane.color.g
                      << ", " << plane.color.b << ")" << std::endl;
        }

        double ambientLight = configParser.getAmbientLight();
        double diffuseLight = configParser.getDiffuseLight();
        std::cout << "Ambient Light: " << ambientLight << std::endl;
        std::cout << "Diffuse Light: " << diffuseLight << std::endl;

        std::vector<ConfigParser::PointLight> pointLights = configParser.getPointLights();
        std::cout << "Point Lights: " << std::endl;
        for (const auto &pointLight : pointLights)
        {
            std::cout << "  x: " << pointLight.x << ", y: " << pointLight.y << ", z: " << pointLight.z << std::endl;
        }

        std::vector<ConfigParser::DirectionalLight> directionalLights = configParser.getDirectionalLights();
        std::cout << "Directional Lights: " << std::endl;
        for (const auto &directionalLight : directionalLights)
        {
            std::cout << "  x: " << directionalLight.x << ", y: " << directionalLight.y << ", z: " << directionalLight.z << std::endl;
        }
    }
    else
    {
        std::cerr << "Failed to parse configuration file." << std::endl;
    }
}