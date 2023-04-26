//
// Created by victo on 25/04/2023.
//

#include "Intersection.hpp"

Intersection::Intersection(Ray r, std::vector<std::shared_ptr<IPrimitive>> p)
{
    ray = r;
    primitives = p;
}

bool Intersection::does_rayon_intersect(Ray r) const
{
    for (int i = 0; i < primitives.size(); i++) {
        if (primitives[i]->hits(r))
            return true;
    }
    return false;
}

int Intersection::get_index_closer_primitive() const
{
    float distance = 0.0F;
    int j = -1;
    for (int i = 0; i < primitives.size(); i++) {
        if (primitives[i]->hits(ray)) {
            if (distance == 0.0F) {
                distance = primitives[i]->get_hits_distance(ray);
                j = i;
            } else if (primitives[i]->get_hits_distance(ray) < distance) {
                distance = primitives[i]->get_hits_distance(ray);
                j = i;
            }
        }
    }
    return j;
}
