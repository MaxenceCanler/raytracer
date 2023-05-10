//
// Created by max on 4/25/23.
//

#include "ConfigParser.hpp"

ConfigParser::ConfigParser()
        : _resolution({0, 0}),
          _mode(0),
          _bounces_reflection(0),
          _samples(0),
          _origin({0.0, 0.0, 0.0}),
          _target({0.0, 0.0, 0.0}),
          _upguide({0.0, 0.0, 0.0}),
          _aspect_ratio(0.0),
          _spheres(),
          _planes(),
          _pointLights(),
          _directionalLights()
{
}

ConfigParser::~ConfigParser()
{
}

void ConfigParser::parsePrimitive()
{
    parseSpheres();
    parsePlanes();
    parseCylinders();
    parseCones();
}

void ConfigParser::parseLight()
{

    parsePointLights();
    parseDirectionalLights();
}

bool ConfigParser::parseFile(const std::string& filename)
{
    try
    {
        _config.readFile(filename.c_str());

        parseRenderSettings();
        parseCameraSettings();
        parseMaterials();
        parsePrimitive();
        parseLight();
    }
    catch (const libconfig::FileIOException& fioex)
    {
        std::cerr << "I/O error while reading file." << std::endl;
        return false;
    }
    catch (const libconfig::ParseException& pex)
    {
        std::cerr << "Parse error at " << pex.getFile() << ":" << pex.getLine()
                  << " - " << pex.getError() << std::endl;
        return false;
    }
    return true;
}

void ConfigParser::parseRenderSettings()
{
    _config.lookupValue("render.resolution.width", _resolution.width);
    _config.lookupValue("render.resolution.height", _resolution.height);
    _config.lookupValue("render.mode", _mode);
    _config.lookupValue("render.bounces_reflection", _bounces_reflection);
    _config.lookupValue("render.samples", _samples);
}

void ConfigParser::parseCameraSettings()
{
    _config.lookupValue("camera.resolution.width", _resolution.width);
    _config.lookupValue("camera.resolution.height", _resolution.height);

    _config.lookupValue("camera.origin.x", _origin.x);
    _config.lookupValue("camera.origin.y", _origin.y);
    _config.lookupValue("camera.origin.z", _origin.z);

    _config.lookupValue("camera.target.x", _target.x);
    _config.lookupValue("camera.target.y", _target.y);
    _config.lookupValue("camera.target.z", _target.z);

    _config.lookupValue("camera.upguide.x", _upguide.x);
    _config.lookupValue("camera.upguide.y", _upguide.y);
    _config.lookupValue("camera.upguide.z", _upguide.z);
    _config.lookupValue("camera.fov", _fov);

    _aspect_ratio = static_cast<double>(_resolution.width) / static_cast<double>(_resolution.height);
}

void ConfigParser::parseMaterials()
{
    libconfig::Setting& materialsSetting = _config.lookup("materials.materials");

    for (int i = 0; i < materialsSetting.getLength(); ++i)
    {
        Material material;
        materialsSetting[i]["color"].lookupValue("r", material.color.r);
        materialsSetting[i]["color"].lookupValue("g", material.color.g);
        materialsSetting[i]["color"].lookupValue("b", material.color.b);
        materialsSetting[i].lookupValue("roughness", material.roughness);
        materialsSetting[i].lookupValue("reflectance", material.reflectance);
        _materials.push_back(material);
    }
}

void ConfigParser::parseSpheres()
{
    libconfig::Setting& spheresSetting = _config.lookup("primitives.spheres");

    for (int i = 0; i < spheresSetting.getLength(); ++i)
    {
        Sphere sphere;
        spheresSetting[i]["center"].lookupValue("x", sphere.center.x);
        spheresSetting[i]["center"].lookupValue("y", sphere.center.y);
        spheresSetting[i]["center"].lookupValue("z", sphere.center.z);
        spheresSetting[i].lookupValue("radius", sphere.radius);
        spheresSetting[i].lookupValue("index_material", sphere.index_material);
        _spheres.push_back(sphere);
    }
}

void ConfigParser::parsePlanes()
{
    libconfig::Setting& planesSetting = _config.lookup("primitives.planes");

    for (int i = 0; i < planesSetting.getLength(); ++i)
    {
        Plane plane;
        planesSetting[i]["origin"].lookupValue("x", plane.origin.x);
        planesSetting[i]["origin"].lookupValue("y", plane.origin.y);
        planesSetting[i]["origin"].lookupValue("z", plane.origin.z);
        planesSetting[i]["normal"].lookupValue("x", plane.normal.x);
        planesSetting[i]["normal"].lookupValue("y", plane.normal.y);
        planesSetting[i]["normal"].lookupValue("z", plane.normal.z);
        planesSetting[i].lookupValue("index_material", plane.index_material);
        _planes.push_back(plane);
    }
}

void ConfigParser::parseCylinders()
{
    libconfig::Setting& cylindersSetting = _config.lookup("primitives.cylinders");

    for (int i = 0; i < cylindersSetting.getLength(); ++i)
    {
        Cylinder cylinder;
        cylindersSetting[i]["origin"].lookupValue("x", cylinder.origin.x);
        cylindersSetting[i]["origin"].lookupValue("y", cylinder.origin.y);
        cylindersSetting[i]["origin"].lookupValue("z", cylinder.origin.z);
        cylindersSetting[i]["direction"].lookupValue("x", cylinder.direction.x);
        cylindersSetting[i]["direction"].lookupValue("y", cylinder.direction.y);
        cylindersSetting[i]["direction"].lookupValue("z", cylinder.direction.z);
        cylindersSetting[i].lookupValue("index_material", cylinder.index_material);
        _cylinders.push_back(cylinder);
    }
}

void ConfigParser::parseCones()
{
    libconfig::Setting& conesSetting = _config.lookup("primitives.cones");

    for (int i = 0; i < conesSetting.getLength(); ++i)
    {
        Cone cone;
        conesSetting[i]["origin"].lookupValue("x", cone.origin.x);
        conesSetting[i]["origin"].lookupValue("y", cone.origin.y);
        conesSetting[i]["origin"].lookupValue("z", cone.origin.z);
        conesSetting[i]["direction"].lookupValue("x", cone.direction.x);
        conesSetting[i]["direction"].lookupValue("y", cone.direction.y);
        conesSetting[i]["direction"].lookupValue("z", cone.direction.z);
        conesSetting[i].lookupValue("angle", cone.angle);
        conesSetting[i].lookupValue("index_material", cone.index_material);
        _cones.push_back(cone);
    }
}

void ConfigParser::parsePointLights()
{
    libconfig::Setting& pointLightsSetting = _config.lookup("lights.point");
    for (int i = 0; i < pointLightsSetting.getLength(); ++i)
    {
        PointLight pointLight;
        pointLightsSetting[i]["position"].lookupValue("x", pointLight.position.x);
        pointLightsSetting[i]["position"].lookupValue("y", pointLight.position.y);
        pointLightsSetting[i]["position"].lookupValue("z", pointLight.position.z);
        pointLightsSetting[i]["color"].lookupValue("r", pointLight.color.r);
        pointLightsSetting[i]["color"].lookupValue("g", pointLight.color.g);
        pointLightsSetting[i]["color"].lookupValue("b", pointLight.color.b);
        pointLightsSetting[i].lookupValue("intensity", pointLight.intensity);
        _pointLights.push_back(pointLight);
    }
}

void ConfigParser::parseDirectionalLights()
{
    libconfig::Setting& directionalLightsSetting = _config.lookup("lights.directional");
    for (int i = 0; i < directionalLightsSetting.getLength(); ++i)
    {
        DirectionalLight directionalLight;
        directionalLightsSetting[i]["direction"].lookupValue("x", directionalLight.direction.x);
        directionalLightsSetting[i]["direction"].lookupValue("y", directionalLight.direction.y);
        directionalLightsSetting[i]["direction"].lookupValue("z", directionalLight.direction.z);
        directionalLightsSetting[i]["color"].lookupValue("r", directionalLight.color.r);
        directionalLightsSetting[i]["color"].lookupValue("g", directionalLight.color.g);
        directionalLightsSetting[i]["color"].lookupValue("b", directionalLight.color.b);
        directionalLightsSetting[i].lookupValue("intensity", directionalLight.intensity);
        _directionalLights.push_back(directionalLight);
    }
}

int ConfigParser::getMode() const
{
    return _mode;
}

ConfigParser::Resolution ConfigParser::getResolution() const
{
    return _resolution;
}

int ConfigParser::getBouncesReflection() const
{
    return _bounces_reflection;
}

int ConfigParser::getSamples() const
{
    return _samples;
}

ConfigParser::Vector ConfigParser::getOrigin() const
{
    return _origin;
}

ConfigParser::Vector ConfigParser::getTarget() const
{
    return _target;
}

ConfigParser::Vector ConfigParser::getUpguide() const
{
    return _upguide;
}

double ConfigParser::getAspectRatio() const
{
    return _aspect_ratio;
}

const std::vector<ConfigParser::Material> &ConfigParser::getMaterials() const
{
    return _materials;
}

const std::vector<ConfigParser::Sphere> &ConfigParser::getSpheres() const
{
    return _spheres;
}

const std::vector<ConfigParser::Plane> &ConfigParser::getPlanes() const
{
    return _planes;
}

const std::vector<ConfigParser::Cylinder>& ConfigParser::getCylinders() const
{
    return _cylinders;
}

const std::vector<ConfigParser::Cone>& ConfigParser::getCones() const
{
    return _cones;
}

std::vector<ConfigParser::PointLight> ConfigParser::getPointLights() const
{
    return _pointLights;
}

std::vector<ConfigParser::DirectionalLight> ConfigParser::getDirectionalLights() const
{
    return _directionalLights;
}

double ConfigParser::getFov() const
{
    return _fov;
}
