#include <cstdlib>
#include <bit>
#include <format>
#include <stdexcept>
#include "tc/misc/color.hpp"
#include "tc/misc/misc.hpp"

Tc::Color::Color() {}

Tc::Color::Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    Rgba[0] = r;
    Rgba[1] = g;
    Rgba[2] = b;
    Rgba[3] = a;
}

Tc::Color Tc::Color::WithAlpha(unsigned char a) const
{
    return Color(Rgba[0], Rgba[1], Rgba[2], a);
}

Tc::Color Tc::Color::operator+(const Tc::Color& other)
{
    return Color(
        Tc::Clamp(Rgba[0] + other.Rgba[0], 0, 255),
        Tc::Clamp(Rgba[1] + other.Rgba[1], 0, 255),
        Tc::Clamp(Rgba[2] + other.Rgba[2], 0, 255),
        Tc::Clamp(Rgba[3] + other.Rgba[3], 0, 255));
}

Tc::Color& Tc::Color::operator+=(const Color& other)
{
    *this = *this + other;
    return *this;
}

Tc::Color Tc::Color::operator-(const Color& other)
{
    return Color(
        Tc::Clamp(Rgba[0] - other.Rgba[0], 0, 255),
        Tc::Clamp(Rgba[1] - other.Rgba[1], 0, 255),
        Tc::Clamp(Rgba[2] - other.Rgba[2], 0, 255),
        Tc::Clamp(Rgba[3] - other.Rgba[3], 0, 255));
}

Tc::Color& Tc::Color::operator-=(const Color& other)
{
    *this = *this - other;
    return *this;
}

Tc::Color Tc::Color::operator*(const unsigned char& other)
{
    return Color(
        Tc::Clamp(Rgba[0] * other, 0, 255),
        Tc::Clamp(Rgba[1] * other, 0, 255),
        Tc::Clamp(Rgba[2] * other, 0, 255),
        Tc::Clamp(Rgba[3] * other, 0, 255));
}

Tc::Color Tc::Color::operator*(const float& other)
{
    return Color(
        Tc::Clamp(static_cast<int>(Rgba[0] * other), 0, 255),
        Tc::Clamp(static_cast<int>(Rgba[1] * other), 0, 255),
        Tc::Clamp(static_cast<int>(Rgba[2] * other), 0, 255),
        Tc::Clamp(static_cast<int>(Rgba[3] * other), 0, 255));
}

Tc::Color& Tc::Color::operator*=(const float& other)
{
    *this = *this * other;
    return *this;
}

Tc::Color Tc::Color::operator/(const unsigned char& other)
{
    return Color(
        Rgba[0] / other,
        Rgba[1] / other,
        Rgba[2] / other,
        Rgba[3] / other);
}

Tc::Color Tc::Color::operator/(const float& other)
{
    return *this * (1.0f / other);
}

Tc::Color& Tc::Color::operator/=(const float& other)
{
    *this = *this / other;
    return *this;
}

bool Tc::Color::operator==(const Color& other)
{
    return Uint == other.Uint;
}

bool Tc::Color::operator!=(const Color& other)
{
    return !(*this == other);
}

Tcj::JsonValue Tc::Color::SerializeJson() const
{
    //converting from little endian to big endian since colors in memory go starting from red and in string they should start from alpha
    return Tcj::JsonValue(std::format("{:x}", std::byteswap(Uint)));
}

void Tc::Color::DeserializeJson(const Tcj::JsonValue& json)
{
    std::string str = json.AsString();
    if (str.length() > 8 || str.length() < 6)
        throw std::runtime_error("Color string should contain it's hexadecimal representation, starting from red and ending with blue/alpha value.");

    Uint = strtoul(str.data(), nullptr, 16);
    Uint = std::byteswap(Uint);

    //alpha value is not given in a string, therefore it's zero and after swapping 'Uint' bytes red value will be equal to zero, green value will be equal to red value from the string, etc.
    //so 'Uint' must be shifted left by one byte
    if (str.length() < 8)
        Uint = Uint << 8;
}
