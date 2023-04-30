//
// Created by victo on 25/04/2023.
//

#include "Intersection.hpp"

int get_index_closer_primitive(Ray &ray, std::vector<std::shared_ptr<IPrimitive>> primitives)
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

Intersection::Intersection(Ray r, std::vector<std::shared_ptr<IPrimitive>> p)
{
    index = get_index_closer_primitive(r, p);
    if (index >= 0) {
        Ray ray;
        t = p[index]->get_hits_distance(r);
        point = p[index]->get_hits_point(r);
        normal = p[index]->get_normal(point);
    } else {
        Ray ray;
        t = -1.0F;
        point = Point3D(0.0F, 0.0F, 0.0F);
        normal = Vector3D(0.0F, 0.0F, 0.0F);
    }

}
