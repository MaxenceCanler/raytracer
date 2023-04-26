//
// Created by max on 4/25/23.
//

#ifndef INPUT_CONFIGPARSER_HPP
#define INPUT_CONFIGPARSER_HPP

#include <iostream>
#include <libconfig.h++>
#include <vector>

class ConfigParser
{
public:
    ConfigParser();
    ~ConfigParser();

    bool parseFile(const std::string &filename);

    struct Resolution
    {
        int width;
        int height;
    };

    struct Position
    {
        int x;
        int y;
        int z;
    };

    struct Rotation
    {
        double x;
        double y;
        double z;
    };

    struct Color
    {
        int r;
        int g;
        int b;
    };

    struct Sphere
    {
        Position position;
        int radius;
        Color color;
    };

    struct Plane
    {
        std::string axis;
        int position;
        Color color;
    };

    struct PointLight
    {
        int x;
        int y;
        int z;
    };

    struct DirectionalLight
    {
        int x;
        int y;
        int z;
    };

    Resolution getResolution() const;
    Position getPosition() const;
    Rotation getRotation() const;
    double getFieldOfView() const;

    const std::vector<Sphere> &getSpheres() const;
    const std::vector<Plane> &getPlanes() const;

    double getAmbientLight() const;
    double getDiffuseLight() const;
    std::vector<PointLight> getPointLights() const;
    std::vector<DirectionalLight> getDirectionalLights() const;

    void parseCameraSettings();

    void parsePrimitive();
    void parseSpheres();
    void parsePlanes();

    void parseLight();
    void parseAmbientLight();
    void parseDiffuseLight();
    void parsePointLights();
    void parseDirectionalLights();

private:
    libconfig::Config _config;
    Resolution _resolution;
    Position _position;
    Rotation _rotation;
    double _fieldOfView;

    std::vector<Sphere> _spheres;
    std::vector<Plane> _planes;

    double _ambientLight;
    double _diffuseLight;
    std::vector<PointLight> _pointLights;
    std::vector<DirectionalLight> _directionalLights;
};

#endif //INPUT_CONFIGPARSER_HPP
