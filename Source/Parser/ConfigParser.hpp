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

    struct Vector
    {
        float x;
        float y;
        float z;
    };

    struct Color
    {
        int r;
        int g;
        int b;
    };

    struct Material
    {
        Color color;
        float roughness;
        float reflectance;
    };

    struct Sphere
    {
        Vector center;
        float radius;
        int index_material;
    };

    struct Plane
    {
        Vector origin;
        Vector normal;
        int index_material;
    };

    struct PointLight

    {
        Vector position;
        Color color;
        float intensity;
    };

    struct DirectionalLight
    {
        Vector direction;
        Color color;
        float intensity;
    };

    struct Cylinder
    {
        Vector origin;
        Vector direction;
        float radius;
        int index_material;
    };

    struct Cone
    {
        Vector origin;
        Vector direction;
        float angle;
        int index_material;
    };

    int getMode() const;
    Resolution getResolution() const;
    int getBouncesReflection() const;
    int getSamples() const;

    Vector getOrigin() const;
    Vector getTarget() const;
    Vector getUpguide() const;
    double getAspectRatio() const;
    double getFov() const;

    const std::vector<Material> &getMaterials() const;

    const std::vector<Sphere> &getSpheres() const;
    const std::vector<Plane> &getPlanes() const;
    const std::vector<Cylinder> &getCylinders() const;
    const std::vector<Cone> &getCones() const;

    std::vector<PointLight> getPointLights() const;
    std::vector<DirectionalLight> getDirectionalLights() const;

    void parseRenderSettings();
    void parseCameraSettings();

    void parseMaterials();

    void parsePrimitive();
    void parseSpheres();
    void parsePlanes();
    void parseCylinders();
    void parseCones();

    void parseLight();
    void parsePointLights();
    void parseDirectionalLights();

private:
    libconfig::Config _config;

    int _mode;
    Resolution _resolution;
    int _bounces_reflection;
    int _samples;

    Vector _origin;
    Vector _target;
    Vector _upguide;
    double _aspect_ratio;
    double _fov;

    std::vector<Material> _materials;

    std::vector<Sphere> _spheres;
    std::vector<Plane> _planes;
    std::vector<Cylinder> _cylinders;
    std::vector<Cone> _cones;

    std::vector<PointLight> _pointLights;
    std::vector<DirectionalLight> _directionalLights;
};

#endif //INPUT_CONFIGPARSER_HPP
