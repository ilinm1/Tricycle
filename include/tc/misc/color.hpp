#pragma once

#include "serializer.hpp"

namespace Tc
{
    struct Color : Tc::Serializer::Serializable
    {
        union
        {
            unsigned char Rgba[4];
            unsigned int Uint = 0;
        };

        TCS_FIELD_INFO(Color, Uint);

        Color();

        Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255);

        Color WithAlpha(unsigned char a) const;

        Color operator+(const Color& other);

        Color& operator+=(const Color& other);

        Color operator-(const Color& other);

        Color& operator-=(const Color& other);

        Color operator*(const unsigned char& other);

        Color operator*(const float& other);

        Color& operator*=(const float& other);

        Color operator/(const unsigned char& other);

        Color operator/(const float& other);

        Color& operator/=(const float& other);

        bool operator==(const Color& other);

        bool operator!=(const Color& other);

        Tcj::JsonValue SerializeJson() const override;

        void DeserializeJson(const Tcj::JsonValue& json) override;
    };

    #define COLOR_TRANSPARENT Tc::Color {}
    #define COLOR_WHITE Tc::Color(255, 255, 255)
    #define COLOR_BLACK Tc::Color(0, 0, 0)
    #define COLOR_GREY Tc::Color(128, 128, 128)
    #define COLOR_RED Tc::Color(255, 0, 0)
    #define COLOR_GREEN Tc::Color(0, 255, 0)
    #define COLOR_BLUE Tc::Color(0, 0, 255)
}

TCS_TYPE_NAME(Tc::Color);
