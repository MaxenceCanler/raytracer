//
// Created by max on 4/25/23.
//

#include "ConfigParser.hpp"

ConfigParser::ConfigParser()
        : _resolution({0, 0}),
          _position({0, 0, 0}),
          _rotation({0.0, 0.0, 0.0}),
          _fieldOfView(0.0),
          _spheres(),
          _planes(),
        _ambientLight(0.0),
        _diffuseLight(0.0),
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
}

void ConfigParser::parseLight()
{
    parseAmbientLight();
    parseDiffuseLight();

    parsePointLights();
    parseDirectionalLights();
}

bool ConfigParser::parseFile(const std::string& filename)
{
    try
    {
        _config.readFile(filename.c_str());

        parseCameraSettings();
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

void ConfigParser::parseCameraSettings()
{
    _config.lookupValue("camera.resolution.width", _resolution.width);
    _config.lookupValue("camera.resolution.height", _resolution.height);

    _config.lookupValue("camera.position.x", _position.x);
    _config.lookupValue("camera.position.y", _position.y);
    _config.lookupValue("camera.position.z", _position.z);

    _config.lookupValue("camera.rotation.x", _rotation.x);
    _config.lookupValue("camera.rotation.y", _rotation.y);
    _config.lookupValue("camera.rotation.z", _rotation.z);

    _config.lookupValue("camera.fieldOfView", _fieldOfView);
}

void ConfigParser::parseSpheres()
{
    libconfig::Setting& spheresSetting = _config.lookup("primitives.spheres");

    for (int i = 0; i < spheresSetting.getLength(); ++i)
    {
        Sphere sphere;
        spheresSetting[i].lookupValue("x", sphere.position.x);
        spheresSetting[i].lookupValue("y", sphere.position.y);
        spheresSetting[i].lookupValue("z", sphere.position.z);
        spheresSetting[i].lookupValue("r", sphere.radius);
        spheresSetting[i]["color"].lookupValue("r", sphere.color.r);
        spheresSetting[i]["color"].lookupValue("g", sphere.color.g);
        spheresSetting[i]["color"].lookupValue("b", sphere.color.b);
        _spheres.push_back(sphere);
    }
}

void ConfigParser::parsePlanes()
{
    libconfig::Setting& planesSetting = _config.lookup("primitives.planes");

    for (int i = 0; i < planesSetting.getLength(); ++i)
    {
        Plane plane;
        planesSetting[i].lookupValue("axis", plane.axis);
        planesSetting[i].lookupValue("position", plane.position);
        planesSetting[i]["color"].lookupValue("r", plane.color.r);
        planesSetting[i]["color"].lookupValue("g", plane.color.g);
        planesSetting[i]["color"].lookupValue("b", plane.color.b);
        _planes.push_back(plane);
    }
}

void ConfigParser::parseAmbientLight()
{
    _config.lookupValue("lights.ambient", _ambientLight);
}

void ConfigParser::parseDiffuseLight()
{
    _config.lookupValue("lights.diffuse", _diffuseLight);
}

void ConfigParser::parsePointLights()
{
    libconfig::Setting& pointLightsSetting = _config.lookup("lights.point");
    for (int i = 0; i < pointLightsSetting.getLength(); ++i)
    {
        PointLight pointLight;
        pointLightsSetting[i].lookupValue("x", pointLight.x);
        pointLightsSetting[i].lookupValue("y", pointLight.y);
        pointLightsSetting[i].lookupValue("z", pointLight.z);
        _pointLights.push_back(pointLight);
    }
}

void ConfigParser::parseDirectionalLights()
{
    libconfig::Setting& directionalLightsSetting = _config.lookup("lights.directional");
    for (int i = 0; i < directionalLightsSetting.getLength(); ++i)
    {
        DirectionalLight directionalLight;
        directionalLightsSetting[i].lookupValue("x", directionalLight.x);
        directionalLightsSetting[i].lookupValue("y", directionalLight.y);
        directionalLightsSetting[i].lookupValue("z", directionalLight.z);
        _directionalLights.push_back(directionalLight);
    }
}

ConfigParser::Resolution ConfigParser::getResolution() const
{
    return _resolution;
}

ConfigParser::Position ConfigParser::getPosition() const
{
    return _position;
}

ConfigParser::Rotation ConfigParser::getRotation() const
{
    return _rotation;
}

double ConfigParser::getFieldOfView() const
{
    return _fieldOfView;
}

const std::vector<ConfigParser::Sphere> &ConfigParser::getSpheres() const
{
    return _spheres;
}

const std::vector<ConfigParser::Plane> &ConfigParser::getPlanes() const
{
    return _planes;
}

double ConfigParser::getAmbientLight() const
{
    return _ambientLight;
}

double ConfigParser::getDiffuseLight() const
{
    return _diffuseLight;
}

std::vector<ConfigParser::PointLight> ConfigParser::getPointLights() const
{
    return _pointLights;
}

std::vector<ConfigParser::DirectionalLight> ConfigParser::getDirectionalLights() const
{
    return _directionalLights;
}
