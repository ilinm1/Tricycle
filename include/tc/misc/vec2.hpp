#pragma once

#include <cmath>
#include "serializer.hpp"

#define PI 3.141592

namespace Tcs = Tc::Serializer;

namespace Tc
{
    struct Vec2 : Tcs::Serializable
    {
        float X;
        float Y;

        TCS_FIELD_INFO(Vec2, X, Y);

        Vec2() : X(0), Y(0) {};

        Vec2(float xy) : X(xy), Y(xy) {}

        Vec2(float x, float y) : X(x), Y(y) {}

        //returns vector with maximal component values of both input vectors
        static Vec2 Max(Vec2 a, Vec2 b);

        //returns vector with minimal component values of both input vectors
        static Vec2 Min(Vec2 a, Vec2 b);

        //angle should be in radians
        static Vec2 FromAngle(float angle);

        //returns vector's angle in radians; however it is NOT in 0 - 2*PI range, you can use 'NormalizeAngle' to convert it if needed
        float ToAngle();

        //returns vector with rounded values of this vector's components
        Vec2 Round();

        Vec2 Floor();

        Vec2 Ceil();

        Vec2 Rotated(float angle);

        float Length();

        //returns dot product of this vector and 'v'
        float Dotp(const Vec2& v);

        Vec2 Normalized();

        //returns vector with absolute values of this vector's components
        Vec2 Abs();

        Vec2 operator+(const Vec2& other);

        Vec2& operator+=(const Vec2& other);

        Vec2 operator-(const Vec2& other);

        Vec2& operator-=(const Vec2& other);

        Vec2 operator*(const float& other);

        Vec2& operator*=(const float& other);

        Vec2 operator/(const float& other);

        Vec2& operator/=(const float& other);

        bool operator==(const Vec2& other);

        bool operator!=(const Vec2& other);
    };
    TCS_TYPE_NAME(Tc::Vec2);
}
