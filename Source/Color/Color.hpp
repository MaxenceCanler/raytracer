//
// Created by victor on 4/25/23.
//

#ifndef B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_COLOR_HPP
    #define B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_COLOR_HPP


class Color {
    public:
        int r,g, b;

        Color();
        Color(int r, int g, int b);

        virtual ~Color() = default;

        void clamp(int min = 0, int max = 255);

        Color& operator =(const Color& c);
        Color& operator +=(const Color& c);
        Color& operator /= (float f);
        Color& operator *=(const Color& c);
        Color& operator *=(float f);
};

inline Color operator +(const Color& c1, const Color& c2)
{
    return Color(c1.r + c2.r,
                 c1.g + c2.g,
                 c1.b + c2.b);
}

inline Color operator /(const Color& c, float f)
{
    return Color(c.r / f,
                 c.g / f,
                 c.b / f);
}

inline Color operator *(const Color& c1, const Color& c2)
{
    return Color(c1.r * c2.r,
                 c1.g * c2.g,
                 c1.b * c2.b);
}

inline Color operator *(const Color& c, float f)
{
    return Color(c.r * f,
                 c.g * f,
                 c.b * f);
}

inline Color operator *(float f, const Color& c)
{
    return Color(f * c.r,
                 f * c.g,
                 f * c.b);
}

#endif //B_OOP_400_LIL_4_1_BSRAYTRACER_VICTOR_BRAUN_COLOR_HPP
