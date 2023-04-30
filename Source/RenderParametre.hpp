//
// Created by victo on 29/04/2023.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_RENDERPARAMETRE_HPP
#define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_RENDERPARAMETRE_HPP

class RenderParametre {
    public:
        RenderParametre(int width, int height, int bounces_reflection, int samples) : width(width), height(height), bounces_reflection(bounces_reflection), samples(samples) {}
        ~RenderParametre() = default;
        int width = 1920;
        int height = 1080;
        int bounces_reflection = 4;
        int samples = 1;
};


#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_RENDERPARAMETRE_HPP
