#pragma once

#include <iostream>
#include <string>
#include <limits>
#include "vec2.hpp"

//various methods that I don't know where to put

namespace Tc
{
    void Log(std::string msg);

    bool IsPointInBox(Vec2 point, Vec2 lb, Vec2 rt);

    float Clamp(float v, float min, float max);

    //converts the given angle to 0 - 2*PI range
    float NormalizeAngle(float angle);

    //normalizes and subtracts 'b' from 'a'
    float SubtractAngles(float a, float b);

    //saturating unsigned addition; sums 'a' and 'b' and keeps the result below T's max value instead of overflowing
    template <class T>
    inline T AddSat(T a, T b)
    {
        T result = a + b;
        return result | -(a < result);
    }

    //saturating unsigned subtraction; subtracts 'a' and 'b' and keeps the result above T's min value instead of overflowing
    template <class T>
    inline T SubSat(T a, T b)
    {
        T result = a - b;
        return result & -(result <= a);
    }

    //saturating unsigned multiplication; multiplies 'a' and 'b' and keeps the result below T's max value instead of overflowing
    template <class T>
    inline T MulSat(T a, T b)
    {
        T max = std::numeric_limits<T>::max();
        if (b > max / a)
            return max;
        return a * b;
    }
}
