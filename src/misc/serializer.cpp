#include "tc/misc/serializer.hpp"

namespace Tcs = Tc::Serializer;
namespace Tcj = Tc::Json;

//binary serialization

//automatic (de)serialization logic - see 'serializer.hpp' for more details

//automatically serializes basic types as well as classes inherited from the 'Serializable'
//returned pointer points to the byte after the end of the serialized data
char* Tcs::AutoSerializeBasic(const Serializable& obj, char* data)
{
	const char* objPtr = reinterpret_cast<const char*>(&obj);
	std::vector<Serializable*> classes;
	for (const FieldInfo& info : obj.GetFieldInfo())
	{
		const void* fieldPtr = objPtr + info.Offset;

		if (info.IsClass)
		{
			if (info.IsString)
				data = AutoSerializeString(*reinterpret_cast<const std::string*>(fieldPtr), data);

			if (info.IsSerializable)
				data = static_cast<const Serializable*>(fieldPtr)->Serialize(data);
		}
		else
		{
			std::memcpy(data, fieldPtr, info.Size);
			data += info.Size;
		}
	}

	return data;
}

//automatically deserializes basic types as well as classes inherited from the 'Serializable'
//returned pointer points to the byte after the end of the deserialized data
char* Tcs::AutoDeserializeBasic(Serializable& obj, const char* data)
{
	char* objPtr = reinterpret_cast<char*>(&obj);

	for (const FieldInfo& info : obj.GetFieldInfo())
	{
		void* fieldPtr = objPtr + info.Offset;

		if (info.IsClass)
		{
			if (info.IsString)
				data = AutoDeserializeString(*reinterpret_cast<std::string*>(fieldPtr), data);

			if (info.IsSerializable)
				data = static_cast<Serializable*>(fieldPtr)->Deserialize(data);
		}
		else
		{
			std::memcpy(fieldPtr, data, info.Size);
			data += info.Size;
		}
	}

	return const_cast<char*>(data);
}

char* Tcs::AutoSerializeString(const std::string& str, char* data)
{
	unsigned int length = str.length() + 1;
	std::memcpy(data, str.data(), length);
	data += length;
	return data;
}

char* Tcs::AutoDeserializeString(std::string& str, const char* data)
{
	unsigned int length = std::strlen(data) + 1;
	str.resize(std::strlen(data));
	std::memcpy(str.data(), data, length);
	data += length;
	return const_cast<char*>(data);
}

//JSON serialization

/*
automatically serializes some of the fundamental types (int, float, double, bool) as well as classes inherited from the 'Serializable'
supports less types than binary serialization because the former can copy types like enums, arrays, unions, etc. without knowing their exact type
while in case of JSON we must know everything about the type to properly represent it
it's possible to serialize the afformentioned types to strings/arrays containing their binary data but that misses the point of having human-readable JSON serialization
*/
Tcj::JsonValue Tcs::AutoSerializeBasicJson(const Serializable& obj)
{
	const char* objPtr = reinterpret_cast<const char*>(&obj);
	std::unordered_map<std::string, Tcj::JsonValue> result;

	for (const FieldInfo& info : obj.GetFieldInfo())
	{
		const void* fieldPtr = objPtr + info.Offset;
		Tcj::JsonValue& value = result[info.Name];

		if (info.IsClass)
		{
			if (info.IsString)
				value = Tcj::JsonValue(*static_cast<const std::string*>(fieldPtr));

			if (info.IsSerializable)
				value = static_cast<const Serializable*>(fieldPtr)->SerializeJson();
		}
		else
		{
			//it's ugly, I know
			if (info.TypeName == "char")
			{
				value = Tcj::JsonValue(static_cast<double>(*reinterpret_cast<const char*>(fieldPtr)));
			}
			else if (info.TypeName == "unsigned char")
			{
				value = Tcj::JsonValue(static_cast<double>(*reinterpret_cast<const unsigned char*>(fieldPtr)));
			}
			else if (info.TypeName == "int")
			{
				value = Tcj::JsonValue(static_cast<double>(*reinterpret_cast<const int*>(fieldPtr)));
			}
			else if (info.TypeName == "unsigned int")
			{
				value = Tcj::JsonValue(static_cast<double>(*reinterpret_cast<const unsigned int*>(fieldPtr)));
			}
			else if (info.TypeName == "float")
			{
				value = Tcj::JsonValue(static_cast<double>(*reinterpret_cast<const float*>(fieldPtr)));
			}
			else if (info.TypeName == "double")
			{
				value = Tcj::JsonValue(*reinterpret_cast<const double*>(fieldPtr));
			}
			else if (info.TypeName == "bool")
			{
				value = Tcj::JsonValue(*reinterpret_cast<const bool*>(fieldPtr));
			}
		}
	}

	return Tcj::JsonValue(result);
}

//automatically deserializes some of the fundamental types (int, float, double, bool) as well as classes inherited from the 'Serializable'
//see 'AutoSerializeBasicJson' for more info
void Tcs::AutoDeserializeBasicJson(Serializable& obj, const Tcj::JsonValue& json)
{
	if (!json.IsObject())
		throw std::runtime_error("JSON value is expected to be an object, with field names as keys.");

	char* objPtr = reinterpret_cast<char*>(&obj);

	for (const FieldInfo& info : obj.GetFieldInfo())
	{
		void* fieldPtr = objPtr + info.Offset;
		Tcj::JsonValue value = json.AsObject().at(info.Name);

		if (info.IsClass)
		{
			if (info.IsString)
				AutoDeserializeString(*static_cast<std::string*>(fieldPtr), value.AsString().data());

			if (info.IsSerializable)
				static_cast<Serializable*>(fieldPtr)->DeserializeJson(value);
		}
		else
		{
			if (info.TypeName == "char")
			{
				*reinterpret_cast<char*>(fieldPtr) = static_cast<char>(value.AsNumber());
			}
			else if (info.TypeName == "unsigned char")
			{
				*reinterpret_cast<unsigned char*>(fieldPtr) = static_cast<unsigned char>(value.AsNumber());
			}
			else if (info.TypeName == "int")
			{
				*reinterpret_cast<int*>(fieldPtr) = static_cast<int>(value.AsNumber());
			}
			else if (info.TypeName == "unsigned int")
			{
				*reinterpret_cast<unsigned int*>(fieldPtr) = static_cast<unsigned int>(value.AsNumber());
			}
			else if (info.TypeName == "float")
			{
				*reinterpret_cast<float*>(fieldPtr) = static_cast<float>(value.AsNumber());
			}
			else if (info.TypeName == "double")
			{
				*reinterpret_cast<double*>(fieldPtr) = value.AsNumber();
			}
			else if (info.TypeName == "bool")
			{
				*reinterpret_cast<bool*>(fieldPtr) = value.AsBool();
			}
		}
	}
}

//'Serializable'

Tcs::Serializable::~Serializable() {}

const std::vector<Tcs::FieldInfo>& Tcs::Serializable::GetFieldInfo() const
{
	throw std::runtime_error("No field info provided for this type, use 'TCS_FIELD_INFO'.");
}

unsigned int Tcs::Serializable::GetSerializedDataSize()
{
	unsigned int sum = 0;

	for (const FieldInfo& info : GetFieldInfo())
	{
		sum += info.Size;
	}

	return sum;
}

//serializes 'obj' and writes the result to 'data'; amount of memory required can be obtained using 'GetSerializedDataSize'
//returned pointer points to the byte after the end of the serialized data
char* Tcs::Serializable::Serialize(char* data) const
{
	return AutoSerializeBasic(*this, data);
}

//deserializes 'obj' from 'data'; amount of memory required can be obtained using 'GetSerializedDataSize'
//returned pointer points to the byte after the end of the deserialized data
char* Tcs::Serializable::Deserialize(const char* data)
{
	return AutoDeserializeBasic(*this, data);
}

Tcj::JsonValue Tcs::Serializable::SerializeJson() const
{
	return AutoSerializeBasicJson(*this);
}

void Tcs::Serializable::DeserializeJson(const Tcj::JsonValue& json)
{
	AutoDeserializeBasicJson(*this, json);
}
