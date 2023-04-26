//
// Created by victo on 26/04/2023.
//

#include "Cone.hpp"
#include <cmath>

Cone::Cone(Point3D position, Vector3D direction, float radius, float height, Color color)
        : m_position(position), m_direction(direction), m_radius(radius), m_height(height), m_color(color)
{
}

