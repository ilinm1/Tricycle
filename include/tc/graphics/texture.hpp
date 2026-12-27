#pragma once

#include <vector>
#include <filesystem>
#include "tc/misc/serializer.hpp"

namespace Tcs = Tc::Serializer;

//'Texture', 'TextureDimensions' and 'BitmapFont' classes

namespace Tc::Graphics
{
    //relative to atlas
    struct TextureDimensions
    {
        unsigned int X = 0;
        unsigned int Y = 0;
        unsigned int Width = 0;
        unsigned int Height = 0;
    };

    struct Texture : Tcs::Serializable
    {
        std::filesystem::path Path;
        unsigned int Index = 0; //index in 'Textures' and 'TextureDimensionsVector'; if index is zero then texture is invalid

        Texture();

        Texture(std::filesystem::path path, unsigned int index);

        bool IsValid() const;

        char* Serialize(char* data) const override;

        char* Deserialize(const char* data) override;

        Tcj::JsonValue SerializeJson() const override;

        void DeserializeJson(const Tcj::JsonValue& json) override;
    };

    struct BitmapFont : Tcs::Serializable
    {
        std::filesystem::path Path;
        unsigned int MaxWidth; //in pixels
        unsigned int MaxHeight;

        unsigned int GlyphCount = 0;
        std::vector<std::tuple<unsigned int, unsigned int, unsigned int>> EncodingRanges; //first utf32 codepoint, second codepoint, first glyph index (to avoid having a glyph for every utf codepoint)

        bool IsValid() const;

        char* Serialize(char* data) const override;

        char* Deserialize(const char* data) override;

        Tcj::JsonValue SerializeJson() const override;

        void DeserializeJson(const Tcj::JsonValue& json) override;
    };
}

TCS_TYPE_NAME(Tc::Graphics::Texture);
TCS_TYPE_NAME(Tc::Graphics::BitmapFont);
