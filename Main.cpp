//
// Created by max on 4/25/23.
//

#include <libconfig.h++>
#include <iostream>

#include "Source/Parser/ConfigParser.hpp"

int main()
{
    ConfigParser configParser;

    if (configParser.parseFile("config"))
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

    return 0;
}
