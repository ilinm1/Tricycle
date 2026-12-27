#include <fstream>
#include <filesystem>
#include <unordered_map>
#include <stdexcept>
#include <format>
#include "tc/misc/json.hpp"

namespace Tcj = Tc::Json;

//todo: this can be optimized by removing a billion of string copies

//'JsonValue'

Tcj::JsonValue::JsonValue(const std::unordered_map<std::string, JsonValue>& v) : Value(v), IsNull(false) {}

Tcj::JsonValue::JsonValue(const std::vector<JsonValue>& v) : Value(v), IsNull(false) {}

Tcj::JsonValue::JsonValue(double v) : Value(v), IsNull(false) {}

Tcj::JsonValue::JsonValue(const std::string& v) : Value(v), IsNull(false) {}

Tcj::JsonValue::JsonValue(bool v) : Value(v), IsNull(false) {}

Tcj::JsonValue::JsonValue() : Value(false), IsNull(true) {}

//all of these exist just to reduce the amount of typing and make code a bit more clear
bool Tcj::JsonValue::IsObject() const { return std::holds_alternative<std::unordered_map<std::string, JsonValue>>(Value); }

bool Tcj::JsonValue::IsArray() const { return std::holds_alternative<std::vector<JsonValue>>(Value); }

bool Tcj::JsonValue::IsString() const { return std::holds_alternative<std::string>(Value); }

bool Tcj::JsonValue::IsNumber() const { return std::holds_alternative<double>(Value); }

bool Tcj::JsonValue::IsBool() const { return std::holds_alternative<bool>(Value); }

std::unordered_map<std::string, Tcj::JsonValue>& Tcj::JsonValue::AsObject() { return std::get<std::unordered_map<std::string, Tcj::JsonValue>>(Value); }

std::vector<Tcj::JsonValue>& Tcj::JsonValue::AsArray() { return std::get<std::vector<Tcj::JsonValue>>(Value); }

std::string& Tcj::JsonValue::AsString() { return std::get<std::string>(Value); }

double& Tcj::JsonValue::AsNumber() { return std::get<double>(Value); }

bool& Tcj::JsonValue::AsBool() { return std::get<bool>(Value); }

const std::unordered_map<std::string, Tcj::JsonValue>& Tcj::JsonValue::AsObject() const { return std::get<std::unordered_map<std::string, Tcj::JsonValue>>(Value); }

const std::vector<Tcj::JsonValue>& Tcj::JsonValue::AsArray() const { return std::get<std::vector<Tcj::JsonValue>>(Value); }

const std::string& Tcj::JsonValue::AsString() const { return std::get<std::string>(Value); }

const double& Tcj::JsonValue::AsNumber() const { return std::get<double>(Value); }

const bool& Tcj::JsonValue::AsBool() const { return std::get<bool>(Value); }

//parser

unsigned int FindEndOfObject(std::string str, unsigned int offset)
{
	if (str[offset] == '{' || str[offset] == '[')
	{
		bool obj = str[offset] == '{';
		unsigned int depth = 0;
		for (unsigned int i = offset; i < str.size(); i++)
		{
			if (str[i] == (obj ? '}' : ']'))
			{
				if (!(--depth))
					return i;
			}

			if (str[i] == (obj ? '{' : '['))
				depth++;
		}

		throw std::runtime_error(std::format("No end of an object/array found - '{}...'.", str.substr(offset, 16)));
	}
	else if (str[offset] == '"')
	{
		offset += 1;
		while (true)
		{
			auto end = std::find(str.begin() + offset, str.end(), '"');
			if (end == str.end())
				throw std::runtime_error(std::format("No end of string found - '{}...'", str.substr(offset, 16)));
			if (*(end - 1) != '\\')
				return end - str.begin();
			offset = end - str.begin() + 1;
		}
	}
	else
	{
		auto end = std::find(str.begin() + offset, str.end(), ',');
		if (end == str.end())
			end = std::find(str.begin() + offset, str.end(), '}');
		if (end == str.end())
			end = std::find(str.begin() + offset, str.end(), ']');
		if (end == str.end())
			throw std::runtime_error(std::format("No comma/end of array/end of object found - '{}...'.", str.substr(offset, 16)));
		return end - str.begin() - 1;
	}
}

Tcj::JsonValue JsonParseAny(std::string str);

Tcj::JsonValue JsonParseArray(std::string str)
{
	std::vector<Tcj::JsonValue> values;

	unsigned int index = 0;
	while (true)
	{
		index++;

		unsigned int length = FindEndOfObject(str, index) - index + 1;
		values.push_back(JsonParseAny(str.substr(index, length)));
		index += length;

		if (str[index] == ']')
		{
			return Tcj::JsonValue(values);
		}
		else if (str[index] != ',')
		{
			throw std::runtime_error(std::format("No comma found between values in an array - '{}...'.", str.substr(index, 16)));
		}
	}
}

Tcj::JsonValue JsonParseObject(std::string str)
{
	std::unordered_map<std::string, Tcj::JsonValue> values;

	unsigned int index = 0;
	while (true)
	{
		index++;

		auto sep = std::find(str.begin() + index, str.end(), ':');
		if (sep == str.end())
			throw std::runtime_error(std::format("No separator found in an object's pair - '{}...'.", str.substr(index, 16)));

		//'index' is currently pointing at the key's beginning (a double quote) so we must add 1 to it
		//and 'sep - str.begin()' gives us key's length including quotes so we must subtract 2 from it
		unsigned int keyLength = sep - (str.begin() + index);
		std::string key = str.substr(index + 1, keyLength - 2);

		//'index + keyLength' is pointing at the separator so we must add 1 to it
		unsigned int valueIndex = index + keyLength + 1;
		unsigned int valueLength = FindEndOfObject(str, valueIndex) - valueIndex + 1;
		Tcj::JsonValue value = JsonParseAny(str.substr(valueIndex, valueLength));

		values[key] = value;
		index += keyLength + valueLength + 1; //need to account for the pair's separator - adding 1

		if (str[index] == '}')
		{
			return Tcj::JsonValue(values);
		}
		else if (str[index] != ',')
		{
			throw std::runtime_error(std::format("No comma found between values in an object - '{}...'.", str.substr(index, 16)));
		}
	}
}

Tcj::JsonValue JsonParseAny(std::string str)
{
	if (str[0] == '[')
		return JsonParseArray(str);

	if (str[0] == '{')
		return JsonParseObject(str);

	if (str[0] == '"')
	{
		auto strEnd = std::find(str.begin(), str.end(), '"');
		if (strEnd == str.end())
			throw std::runtime_error(std::format("No terminating double quotes found in a string - '{}...'.", str.substr(0, 16)));

		return Tcj::JsonValue(std::string(str, 1, str.length() - 2));
	}

	std::string sub = str.substr(0, 4);
	if (sub == "true")
		return Tcj::JsonValue(true);

	if (sub == "null")
		return Tcj::JsonValue();

	sub = str.substr(0, 5);
	if (sub == "false")
		return Tcj::JsonValue(false);

	char* end;
	double v = std::strtod(str.c_str(), &end);
	if (end != str.c_str())
		return Tcj::JsonValue(v);

	throw std::runtime_error(std::format("Failed to parse a value '{}'.", str));
}

Tcj::JsonValue Tcj::JsonParse(std::string str)
{
	std::string dry; //'str' without whitespaces and newlines
	bool inStr = false; //set if 'i' is currently in a string inside of the JSON object, to avoid removing whitespaces from them
	for (unsigned int i = 0; i < str.length(); i++)
	{
		char ch = str[i];

		if (ch == '"' && str[i - 1] != '\\')
			inStr = !inStr;

		if (!inStr && std::isspace(ch))
			continue;

		dry.push_back(ch);
	}

	return JsonParseAny(dry);
}

Tcj::JsonValue Tcj::JsonFromFile(std::filesystem::path path)
{
	std::fstream file = std::fstream(path, std::fstream::binary | std::fstream::in | std::fstream::ate);
	if (!file.is_open())
		throw std::runtime_error(std::format("Failed to open JSON file: '{}'.", path.string()));

	unsigned int size = file.tellg();
	char* data = new char[size];
	file.seekg(0);
	file.read(data, size);
	Tcj::JsonValue result = JsonParse(std::string(data, size));

	file.close();
	delete[] data;
	return result;
}
