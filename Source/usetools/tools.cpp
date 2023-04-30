//
// Created by victo on 29/04/2023.
//

#include "tools.hpp"

float attenuation_calcul(float distance) {
    return 1.0f + 0.09f * distance + 0.032F * distance * distance;
}