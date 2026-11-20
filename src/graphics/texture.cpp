#include "tc/graphics/graphics.hpp"
#include "tc/graphics/texture.hpp"

namespace Tcg = Tc::Graphics;

//'Texture'

Tcg::Texture::Texture() : Path(), Index() {}

Tcg::Texture::Texture(std::filesystem::path path, unsigned int index) : Path(path), Index(index) {}

bool Tcg::Texture::IsValid()
{
    return Index != 0;
}

char* Tcg::Texture::Serialize(char* data) const
{
    return Tcs::AutoSerializeString(Path.string(), data);
}

char* Tcg::Texture::Deserialize(const char* data)
{
    std::string str;
    data = Tcs::AutoDeserializeString(str, data);
    *this = Tcg::ResolveTexture(str);
    return const_cast<char*>(data);
}

Tcj::JsonValue Tcg::Texture::SerializeJson() const
{
    return Tcj::JsonValue(Path.string());
}

void Tcg::Texture::DeserializeJson(const Tcj::JsonValue& json)
{
    *this = ResolveTexture(json.AsString());
}

//'BitmapFont'

bool Tcg::BitmapFont::IsValid()
{
    return GlyphCount != 0;
}

char* Tcg::BitmapFont::Serialize(char* data) const
{
    return Tcs::AutoSerializeString(Path.string(), data);
}

char* Tcg::BitmapFont::Deserialize(const char* data)
{
    std::string str;
    data = Tcs::AutoDeserializeString(str, data);
    *this = Tcg::ResolveFont(str);
    return const_cast<char*>(data);
}

Tcj::JsonValue Tcg::BitmapFont::SerializeJson() const
{
    return Tcj::JsonValue(Path.string());
}

void Tcg::BitmapFont::DeserializeJson(const Tcj::JsonValue& json)
{
    *this = ResolveFont(json.AsString());
}
