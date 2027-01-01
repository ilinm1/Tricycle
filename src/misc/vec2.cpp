#include "tc/misc/vec2.hpp"

Tc::Vec2::Vec2() : X(0), Y(0) {};

Tc::Vec2::Vec2(float xy) : X(xy), Y(xy) {}

Tc::Vec2::Vec2(float x, float y) : X(x), Y(y) {}

//returns vector with maximal component values of both input vectors
Tc::Vec2 Tc::Vec2::Max(Vec2 a, Vec2 b)
{
    return Vec2(std::max(a.X, b.X), std::max(a.Y, b.Y));
}

//returns vector with minimal component values of both input vectors
Tc::Vec2 Tc::Vec2::Min(Vec2 a, Vec2 b)
{
    return Vec2(std::min(a.X, b.X), std::min(a.Y, b.Y));
}

//angle should be in radians
Tc::Vec2 Tc::Vec2::FromAngle(float angle)
{
    return Vec2(cosf(angle), sinf(angle));
}

//returns vector's angle in radians; however it is NOT in 0 - 2*PI range, you can use 'NormalizeAngle' to convert it if needed
float Tc::Vec2::ToAngle()
{
    if (X == 0.0f)
        return Y > 0.0f ? PI / 2.0f : PI / -2.0f;

    float v = atanf(Y / X);
    return X > 0.0f ? v : v + PI;
}

//returns vector with rounded values of this vector's components
Tc::Vec2 Tc::Vec2::Round()
{
    return Vec2(std::roundf(X), std::roundf(Y));
}

Tc::Vec2 Tc::Vec2::Floor()
{
    return Vec2(std::floorf(X), std::floorf(Y));
}

Tc::Vec2 Tc::Vec2::Ceil()
{
    return Vec2(std::ceilf(X), std::ceilf(Y));
}

Tc::Vec2 Tc::Vec2::Rotated(float angle)
{
    return Vec2(X * cosf(angle) - Y * sinf(angle), Y * cosf(angle) + X * sinf(angle));
}

float Tc::Vec2::Length()
{
    return sqrtf(X * X + Y * Y);
}

//returns dot product of this vector and 'v'
float Tc::Vec2::Dotp(const Vec2& v)
{
    return X * v.X + Y * v.Y;
}

Tc::Vec2 Tc::Vec2::Normalized()
{
    float l = Length();
    return Vec2(X / l, Y / l);
}

//returns vector with absolute values of this vector's components
Tc::Vec2 Tc::Vec2::Abs()
{
    return Vec2{ abs(X), abs(Y) };
}

Tc::Vec2 Tc::Vec2::operator+(const Vec2& other)
{
    return Vec2(X + other.X, Y + other.Y);
}

Tc::Vec2& Tc::Vec2::operator+=(const Vec2& other)
{
    *this = *this + other;
    return *this;
}

Tc::Vec2 Tc::Vec2::operator-(const Vec2& other)
{
    return Vec2(X - other.X, Y - other.Y);
}

Tc::Vec2& Tc::Vec2::operator-=(const Vec2& other)
{
    *this = *this - other;
    return *this;
}

Tc::Vec2 Tc::Vec2::operator*(const float& other)
{
    return Vec2(X * other, Y * other);
}

Tc::Vec2& Tc::Vec2::operator*=(const float& other)
{
    *this = *this * other;
    return *this;
}

Tc::Vec2 Tc::Vec2::operator/(const float& other)
{
    return Vec2(X / other, Y / other);
}

Tc::Vec2& Tc::Vec2::operator/=(const float& other)
{
    *this = *this / other;
    return *this;
}

bool Tc::Vec2::operator==(const Vec2& other)
{
    return X == other.X && Y == other.Y;
}

bool Tc::Vec2::operator!=(const Vec2& other)
{
    return !(*this == other);
}
