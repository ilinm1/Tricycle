#pragma once

#include <filesystem>
#include <algorithm>
#include <vector>
#include <string>
#include <unordered_map>
#include <variant>

//a primitive JSON parser
//https://www.json.org/json-en.html
//https://www.json.org/example.html
namespace Tc::Json
{
	//would've just used 'using JsonValue = std::variant<...>' however I haven't figured out how to define a recursive variant
	//also variants can't store void so we have to add a separate bool when it's null
	struct JsonValue
	{
		bool IsNull;
		std::variant<std::unordered_map<std::string, JsonValue>, std::vector<JsonValue>, std::string, double, bool> Value;

		JsonValue(const std::unordered_map<std::string, JsonValue>& v);

		JsonValue(const std::vector<JsonValue>& v);

		JsonValue(double v);

		JsonValue(const std::string& v);

		JsonValue(bool v);

		JsonValue();

		bool IsObject() const;

		bool IsArray() const;

		bool IsString() const;

		bool IsNumber() const;

		bool IsBool() const;

		std::unordered_map<std::string, JsonValue>& AsObject();

		std::vector<JsonValue>& AsArray();

		std::string& AsString();

		double& AsNumber();

		bool& AsBool();

		const std::unordered_map<std::string, JsonValue>& AsObject() const;

		const std::vector<JsonValue>& AsArray() const;

		const std::string& AsString() const;

		const double& AsNumber() const;

		const bool& AsBool() const;
	};

	//parses the first object/array it sees
	JsonValue JsonParse(std::string str);

	//loads text from 'path' and calls 'JsonParse' on it
	JsonValue JsonFromFile(std::filesystem::path path);
}
