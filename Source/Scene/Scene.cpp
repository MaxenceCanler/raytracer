/*
** EPITECH PROJECT, 2023
** B-OOP-400-LIL-4-1-bsraytracer-victor.braun
** File description:
** Scene
*/

#include "Scene.hpp"
#include <random>
#include <cmath>
#include <algorithm>
#include <thread>

Vector3D random_in_hemisphere(const Vector3D& normal) {
    static std::random_device rd;
    static std::mt19937 generator(rd());
    static std::uniform_real_distribution<float> distribution(0.0f, 1.0f);

    float u1 = distribution(generator);
    float u2 = distribution(generator);

    float r = sqrt(1.0f - u1 * u1);
    float phi = 2 * M_PI * u2;

    Vector3D sample = Vector3D(cos(phi) * r, u1, sin(phi) * r);

    if (dot(sample, normal) < 0) {
        sample = -sample;
    }

    return sample;
}

void shadow_count(Ray ray, std::vector<std::shared_ptr<IPrimitive>> primitives, int *ray_touches)
{
    Ray rayCopy = ray;
    Intersection intersection1(rayCopy, primitives);
    Vector3D tmp = intersection1.point + (intersection1.normal * 0.0001f);
    rayCopy.origin = vector_to_point(tmp);
    rayCopy.direction = random_in_hemisphere(intersection1.normal);
    Intersection intersection2(rayCopy, primitives);
    if (intersection2.t > 0 && intersection2.t < 2) {
        *ray_touches += 1;
    }
}

Color Scene::rayGen(int x, int y, int *ray_touches)
{
    Color newColor;

    Vector2D point((2.0f * x) / renderParametre.width - 1.0f, (-2.0f * y) / renderParametre.height + 1.0f);
    Ray ray = camera.makeRay(point);

    /*SHADOW*/
    shadow_count(ray, primitives, ray_touches);

    /*REFLECTION*/
    Ray rayCopy2 = ray;
    float distance = 0.0f;
    float attenuation = 1.0f;
    float multi = 1.0f;

    Point3D save_point;
    Material material;
    float  precedent = 1.0f;

    for (int i = 0; i < renderParametre.bounces_reflection; i++) {
        Intersection intersection(rayCopy2, primitives);
        if (i > 0) {
            distance = (save_point - intersection.point).length2();
            attenuation = attenuation_calcul(distance);
        }

        if (intersection.index < 0) {
            newColor += Color(135, 206, 235) * precedent;
            break;
        }

        material = materials[primitives[intersection.index]->get_material()];
        newColor += (compute_color(primitives, lights, materials, intersection) * precedent / attenuation);
        multi *= 0.5f;
        Vector3D tmp = intersection.point + (intersection.normal * 0.0001f);
        rayCopy2.origin = vector_to_point(tmp);
        rayCopy2.direction = reflect(-rayCopy2.direction, intersection.normal + material.roughness * random_in_hemisphere(intersection.normal));
        save_point = rayCopy2.origin;
        precedent = material.reflectance;
    }
    return newColor;
}

sf::Image Scene::render_must() {
    sf::Uint8* pixels = new sf::Uint8[renderParametre.width * renderParametre.height * 4];
    sf::Image image;
    image.create(renderParametre.width, renderParametre.height, pixels);

    Color newColor;
    for (int x = 0; x < renderParametre.width; ++x)
    {
        for (int y = 0; y < renderParametre.height; ++y)
        {
            Vector2D point((2.0f * x) / renderParametre.width - 1.0f, (-2.0f * y) / renderParametre.height + 1.0f);
            Ray ray = camera.makeRay(point);
            Intersection intersection(ray, primitives);
            if (intersection.index >= 0)
                newColor = compute_color(primitives, lights, materials, intersection);
            else
                newColor = Color(135, 206, 235);
            image.setPixel(x, y, sf::Color(newColor.r, newColor.g, newColor.b, 255));
        }
    }
    return image;
}


sf::Image Scene::render_could()
{
    sf::Uint8* pixels = new sf::Uint8[renderParametre.width * renderParametre.height * 4];
    sf::Image image;
    image.create(renderParametre.width, renderParametre.height, pixels);

    auto renderTile = [&](int startX, int startY, int endX, int endY)
    {
        int ray_touches = 0;
        for (int x = startX; x < endX; ++x)
        {
            for (int y = startY; y < endY; ++y)
            {
                Color accumulatedColor;
                for (int s = 0; s < renderParametre.samples; ++s)
                {
                    accumulatedColor += rayGen(x, y, &ray_touches);
                }
                float n = 1.0f - (static_cast<float>(ray_touches) / static_cast<float>(renderParametre.samples));
                Color finalColor = accumulatedColor / static_cast<float>(renderParametre.samples);
                finalColor *= n;
                finalColor.clamp();
                image.setPixel(x, y, sf::Color(finalColor.r, finalColor.g, finalColor.b, 255));
                ray_touches = 0;
            }
        }
    };

    int numThreads = std::thread::hardware_concurrency();
    std::vector<std::thread> threads;
    int stripeHeight = renderParametre.height / numThreads;

    for (int i = 0; i < numThreads; ++i)
    {
        int startY = i * stripeHeight;
        int endY = (i == numThreads - 1) ? renderParametre.height : startY + stripeHeight;
        threads.emplace_back(renderTile, 0, startY, renderParametre.width, endY);
    }

    for (auto& t : threads)
    {
        t.join();
    }

    return image;
}