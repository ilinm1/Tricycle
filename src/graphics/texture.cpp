#include "tc/graphics/graphics.hpp"
#include "tc/graphics/texture.hpp"

namespace Tcg = Tc::Graphics;

//'Texture'

Tcg::Texture::Texture() : Path(), Index() {}

Tcg::Texture::Texture(std::filesystem::path path, unsigned int index) : Path(path), Index(index) {}

bool Tcg::Texture::IsValid() const
{
    return Index != 0;
}

char* Tcg::Texture::Serialize(char* data) const
{
    return Tcs::AutoSerializeString(IsValid() ? Path.string() : "", data);
}

char* Tcg::Texture::Deserialize(const char* data)
{
    std::string str;
    data = Tcs::AutoDeserializeString(str, data);

    if (str.empty()) //empty path - invalid texture
    {
        *this = Texture();
    }
    else
    {
        *this = Tcg::ResolveTexture(str);
    }

    return const_cast<char*>(data);
}

Tcj::JsonValue Tcg::Texture::SerializeJson() const
{
    return Tcj::JsonValue(Path.string());
}

void Tcg::Texture::DeserializeJson(const Tcj::JsonValue& json)
{
    const std::string& str = json.AsString();
    if (str.empty())
    {
        *this = Texture();
    }
    else
    {
        *this = ResolveTexture(str);
    }
}

//'BitmapFont'

bool Tcg::BitmapFont::IsValid() const
{
    return GlyphCount != 0;
}

char* Tcg::BitmapFont::Serialize(char* data) const
{
    return Tcs::AutoSerializeString(IsValid() ? Path.string() : "", data);
}

char* Tcg::BitmapFont::Deserialize(const char* data)
{
    std::string str;
    data = Tcs::AutoDeserializeString(str, data);

    if (str.empty())
    {
        *this = BitmapFont();
    }
    else
    {
        *this = Tcg::ResolveFont(str);
    }

    return const_cast<char*>(data);
}

Tcj::JsonValue Tcg::BitmapFont::SerializeJson() const
{
    return Tcj::JsonValue(IsValid() ? Path.string() : "");
}

void Tcg::BitmapFont::DeserializeJson(const Tcj::JsonValue& json)
{
    const std::string& str = json.AsString();
    if (str.empty())
    {
        *this = BitmapFont();
    }
    else
    {
        *this = ResolveFont(str);
    }
}
