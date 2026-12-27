#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <type_traits>
#include <format>
#include "json.hpp"
#include "macros.hpp"

namespace Tcj = Tc::Json;

#define _TCS_TYPE_NAME(type) template<> inline constexpr const char* Tc::Serializer::GetTypeName<type>() { return STRINGIFY(type); }

//use this macro so that type can be used with 'GetTypeName' and 'TypeLookup'
#define TCS_TYPE_NAME(type) \
	_TCS_TYPE_NAME(type) \
	_TCS_TYPE_NAME(type ## *) \
	_TCS_TYPE_NAME(type ## **) \
	namespace { Tc::Serializer::TypeRegistrator CONCAT(TypeRegistrator_, __LINE__) (Tc::Serializer::GenerateTypeInfo<type>()); } \

#define _TCS_FIELD_INFO(field, type) \
	Tc::Serializer::FieldInfo \
	{ \
		STRINGIFY(field), \
		Tc::Serializer::GenerateTypeInfo<decltype(type ## :: ## field)>(), \
		offsetof(type, field) \
	} \

//use this macro to automatically generate 'GetTypeInfo' and 'GetFieldInfo'; first argument is your class type, everything else are fields (members) that should be added
//you don't need to add this if you're not using 'AutoSerializeBasic'/'AutoDeserializeBasic' nor do you need to add fields that won't be serialized
#define TCS_FIELD_INFO(type, ...) \
	const Tc::Serializer::TypeInfo GetTypeInfo() const override \
	{ \
		return Tc::Serializer::GenerateTypeInfo<type>(); \
	} \
	const std::vector<Tc::Serializer::FieldInfo>& GetFieldInfo() const override \
	{ \
		static const std::vector<Tc::Serializer::FieldInfo> info = { MAP_LIST_UD(_TCS_FIELD_INFO, type, __VA_ARGS__) }; \
		return info; \
	} \

namespace Tc::Serializer
{
	struct Serializable;

	using TypeInstantiationFunction = void*(*)(void*);
	using CastToSerializableFunction = Serializable*(*)(void*);

	struct TypeInfo
	{
		std::string Name;
		unsigned int Size;
		bool IsClass;
		bool IsString; //true if type is 'std::string'
		bool IsSerializable; //true if type inherits 'Serializable'
		TypeInstantiationFunction InstantiationFunction;
		CastToSerializableFunction CastToSerializable; //null if class is not serializable
	};

	struct FieldInfo
	{
		const std::string Name;
		const TypeInfo Type;
		const int Offset;
	};

	inline std::unordered_map<std::string, TypeInfo> TypeLookup; //type name -> type info

	struct TypeRegistrator
	{
		TypeRegistrator(TypeInfo info)
		{
			TypeLookup[info.Name] = info;
		}
	};

	/*
	---binary serialization:
	default serialization/deserialization logic is able to handle classes which contain:
	fundamental types (bools, integers, floats...),
	basic compound types (arrays, pointers (obviously only copies the pointer's value, not the data it points to), enums...),
	STL strings,
	and nested classes which inherit from 'Serializable'
	if your class contains anything else (basically any data on heap that must be copied, STL containers, etc) you must write your own 'Serialize' and 'Deserialize' overrides
	(idk if it's possible to implement automatic serialization for STL containers using 'type_traits' or some other methods, my only idea is to parse the type name but I don't want to go that low)
	to reduce the amount of boilerplate you may call 'AutoSerializeBasic'/'AutoDeserializeBasic' to (de)serialize basic types
	and then use 'AutoSerializeVector'/'AutoSerializeMap'/custom logic to (de)serialize everything else
	also note that parent class fields aren't serialized automatically by the derived class (since it's not possible to call a base class method without knowing it's exact type and there may be several base classes)
	so if you want to serialize them too you need to add them to 'TCS_FIELD_INFO' in the derived class/call the base class serialization function in the derived class overload

	---JSON serialization:
	default JSON (de)serialization is able to handle chars, ints, floats, doubles, bools, strings and classes which inherit from 'Serializable'
	for everything else you must write your own 'SerializeJson' and 'DeserializeJson' overrides as is the case with the binary serialization (use 'AutoSerializeBasicJson'/'AutoSerializeVectorJson'/'AutoSerializeMapJson')
	JSON supports less types than binary serialization because the former can copy types like enums, arrays, unions, etc. without knowing their exact type
	while in case of JSON we must know everything about the type to properly represent it
	it's possible to serialize the afformentioned types to strings/arrays containing their binary data but that misses the point of having human-readable JSON serialization
	*/
	struct Serializable
	{
		virtual ~Serializable();

		virtual const TypeInfo GetTypeInfo() const;

		//see 'TCS_FIELD_INFO' macro above
		virtual const std::vector<FieldInfo>& GetFieldInfo() const;

		//serializes 'obj' and writes the result to 'data'; amount of memory required can be obtained using 'GetSerializedDataSize'
		//returned pointer points to the byte after the end of the serialized data
		virtual char* Serialize(char* data) const;

		//deserializes 'obj' from 'data'; amount of memory required can be obtained using 'GetSerializedDataSize'
		//returned pointer points to the byte after the end of the deserialized data
		virtual char* Deserialize(const char* data);

		virtual Tcj::JsonValue SerializeJson() const;

		virtual void DeserializeJson(const Tcj::JsonValue& json);
	};

	//binary serialization

	//automatically serializes basic types (see list above) as well as classes inherited from the 'Serializable'
	//returned pointer points to the byte after the end of the serialized data
	char* AutoSerializeBasic(const Serializable& obj, char* data);

	//automatically deserializes basic types (see list above) as well as classes inherited from the 'Serializable'
	//returned pointer points to the byte after the end of the deserialized data
	char* AutoDeserializeBasic(Serializable& obj, const char* data);

	char* AutoSerializeString(const std::string& str, char* data);

	char* AutoDeserializeString(std::string& str, const char* data);

	template<class T>
	inline char* AutoSerializeVector(const std::vector<T>& vec, char* data)
	{
		if constexpr(std::is_class<T>() && !std::is_base_of<Serializable, T>() && !std::is_same<std::string, T>())
			throw std::runtime_error("Type is not serializable.");

		unsigned int size = vec.size();
		std::memcpy(data, &size, sizeof(unsigned int));
		data += sizeof(unsigned int);

		for (const T& value : vec)
		{
			if constexpr(std::is_same<std::string, T>())
			{
				data = AutoSerializeString(value, data);
			}
			else if constexpr(std::is_class<T>())
			{
				data = static_cast<const Serializable*>(&value)->Serialize(data);
			}
			else if constexpr (std::is_pointer<T>())
			{
				if constexpr (std::is_base_of<Serializable, decltype(*value)>()) //do not merge with the above constexpr or it won't compile
					data = static_cast<const Serializable*>(value)->Serialize(data);
			}
			else
			{
				std::memcpy(data, &value, sizeof(T));
				data += sizeof(T);
			}
		}

		return data;
	}

	template<class T>
	inline char* AutoDeserializeVector(std::vector<T>& vec, const char* data)
	{
		if constexpr (std::is_class<T>() && !std::is_base_of<Serializable, T>() && !std::is_same<std::string, T>())
			throw std::runtime_error("Type is not serializable.");

		unsigned int size;
		std::memcpy(&size, data, sizeof(unsigned int));
		data += sizeof(unsigned int);

		vec.clear();
		for (; size; size--)
		{
			vec.resize(vec.size() + 1);
			T& value = vec.back();

			if constexpr(std::is_same<std::string, T>())
			{
				data = AutoDeserializeString(value, data);
			}
			else if constexpr(std::is_class<T>())
			{
				data = static_cast<Serializable*>(&value)->Deserialize(data);
			}
			else if constexpr (std::is_pointer<T>())
			{
				if constexpr (std::is_base_of<Serializable, decltype(*value)>())
					data = static_cast<const Serializable*>(value)->Deserialize(data);
			}
			else
			{
				std::memcpy(&value, data, sizeof(T));
				data += sizeof(T);
			}
		}

		return const_cast<char*>(data);
	}

	template<class K, class V>
	inline char* AutoSerializeMap(const std::unordered_map<K, V>& map, char* data)
	{
		std::vector<K> keys;
		std::vector<V> values;

		for (auto& pair : map)
		{
			keys.push_back(pair.first);
			values.push_back(pair.second);
		}

		data = AutoSerializeVector(keys, data);
		data = AutoSerializeVector(values, data);

		return data;
	}

	template<class K, class V>
	inline char* AutoDeserializeMap(std::unordered_map<K, V>& map, const char* data)
	{
		std::vector<K> keys;
		std::vector<V> values;

		data = AutoDeserializeVector(keys, data);
		data = AutoDeserializeVector(values, data);

		if (keys.size() != values.size())
			throw std::runtime_error("The amount of keys doesn't match the amount of values.");

		map.clear();
		for (unsigned int i = 0; i < keys.size(); i++)
		{
			map[keys[i]] = values[i];
		}

		return const_cast<char*>(data);
	}

	//JSON serialization

	//automatically serializes some of the fundamental types (int, float, double, bool) as well as classes inherited from the 'Serializable'
	Tcj::JsonValue AutoSerializeBasicJson(const Serializable& obj);

	//automatically deserializes some of the fundamental types (int, float, double, bool) as well as classes inherited from the 'Serializable'
	void AutoDeserializeBasicJson(Serializable& obj, const Tcj::JsonValue& value);

	template<class T>
	inline Tcj::JsonValue AutoSerializeVectorJson(const std::vector<T>& vec)
	{
		if constexpr(std::is_class<T>() && !std::is_base_of<Serializable, T>() && !std::is_same<std::string, T>())
			throw std::runtime_error("Type is not serializable.");

		std::vector<Tcj::JsonValue> result;
		for (const T& value : vec)
		{
			if constexpr(std::is_same<std::string, T>())
			{
				result.push_back(Tcj::JsonValue(value));
			}
			else if constexpr(std::is_class<T>())
			{
				result.push_back(value.SerializeJson());
			}
			else if constexpr (std::is_pointer<T>())
			{
				if constexpr (std::is_base_of<Serializable, decltype(*value)>())
					result.push_back(value->SerializeJson());
			}
			else if (std::is_arithmetic<T>())
			{
				result.push_back(Tcj::JsonValue(static_cast<double>(value)));
			}
		}

		return Json::JsonValue(result);
	}

	template<class T>
	inline void AutoDeserializeVectorJson(std::vector<T>& vec, const Tcj::JsonValue& json)
	{
		if constexpr(std::is_class<T>() && !std::is_base_of<Serializable, T>() && !std::is_same<std::string, T>())
			throw std::runtime_error("Type is not serializable.");

		if (!json.IsArray())
			throw std::runtime_error("JSON value is expected to be an array.");

		vec.clear();
		for (const Tcj::JsonValue& jsonValue : json.AsArray())
		{
			vec.resize(vec.size() + 1);
			T& value = vec.back();

			if constexpr (std::is_same<std::string, T>())
			{
				value = jsonValue.AsString();
			}
			else if constexpr (std::is_class<T>())
			{
				static_cast<Serializable*>(&value)->DeserializeJson(jsonValue);
			}
			else if constexpr (std::is_pointer<T>())
			{
				if constexpr (std::is_base_of<Serializable, decltype(*value)>())
					static_cast<const Serializable*>(value)->DeserializeJson(jsonValue);
			}
			else if (std::is_arithmetic<T>())
			{
				value = static_cast<T>(jsonValue.AsNumber());
			}
		}
	}

	template<class K, class V>
	inline Tcj::JsonValue AutoSerializeMapJson(const std::unordered_map<K, V>& map)
	{
		std::vector<Tcj::JsonValue> result;

		std::vector<K> keys;
		std::vector<V> values;
		for (auto& pair : map)
		{
			keys.push_back(pair.first);
			values.push_back(pair.second);
		}

		std::vector<Tcj::JsonValue> keysSer = AutoSerializeVectorJson(keys).AsArray();
		std::vector<Tcj::JsonValue> valuesSer = AutoSerializeVectorJson(values).AsArray();
		if (keysSer.size() != valuesSer.size())
			throw std::runtime_error("The amount of keys doesn't match the amount of values.");

		for (unsigned int i = 0; i < keysSer.size(); i++)
		{
			result.push_back(Tcj::JsonValue(std::vector<Tcj::JsonValue> { keysSer[i], valuesSer[i] }));
		}

		return Tcj::JsonValue(result);
	}

	template<class K, class V>
	inline void AutoDeserializeMapJson(std::unordered_map<K, V>& map, const Tcj::JsonValue& json)
	{
		if (!json.IsArray())
			throw std::runtime_error("JSON value is expected to be an array of pairs, each pair is also an array with the first element being the key and the second one being the value.");

		std::vector<Tcj::JsonValue> keysSer;
		std::vector<Tcj::JsonValue> valuesSer;
		for (Tcj::JsonValue pair : json.AsArray())
		{
			keysSer.push_back(pair.AsArray()[0]);
			valuesSer.push_back(pair.AsArray()[1]);
		}

		std::vector<K> keys;
		std::vector<V> values;
		AutoDeserializeVectorJson(keys, keysSer);
		AutoDeserializeVectorJson(values, valuesSer);
		if (keys.size() != values.size())
			throw std::runtime_error("The amount of keys doesn't match the amount of values.");

		map.clear();
		for (unsigned int i = 0; i < keys.size(); i++)
		{
			map[keys[i]] = values[i];
		}
	}

	//reflection

	template<class T>
	inline constexpr const char* GetTypeName() { return ".unknown"; }

	template<class T>
	void* InstantiateType(void* ptr)
	{
		if (!ptr)
			ptr = new char[sizeof(T)];
		return new(ptr) T;
	}

	template<class T>
	Serializable* CastToSerializable(void* ptr)
	{
		if constexpr (!std::is_base_of<Serializable, T>())
			throw std::runtime_error("Type is not serializable.");

		return static_cast<Serializable*>(reinterpret_cast<T*>(ptr));
	}

	template<class T>
	inline constexpr TypeInfo GenerateTypeInfo()
	{
		CastToSerializableFunction cfPtr = nullptr;
		if constexpr (std::is_base_of<Serializable, T>())
			cfPtr = &CastToSerializable<T>;

		return TypeInfo
		{
			GetTypeName<T>(),
			sizeof(T),
			std::is_class<T>(),
			std::is_same<std::string, T>(),
			std::is_base_of<Serializable, T>(),
			&InstantiateType<T>,
			cfPtr
		};
	}

	//creates an instance of the type using it's name, 'ptr' should point at the block of memory where an instance should be created, or if 'ptr' is null then new block will be allocated
	//returns pointer to the created instance (equal to 'ptr' if it's not null)
	inline void* InstantiateByName(std::string name, void* ptr = nullptr)
	{
		return TypeLookup[name].InstantiationFunction(ptr);
	}

	//like 'InstantiateByName' but casts the result to 'Serializable' pointer
	inline Serializable* SerializableByName(std::string name, void* ptr = nullptr)
	{
		TypeInfo info = TypeLookup[name];
		return info.CastToSerializable(info.InstantiationFunction(ptr));
	}
}

//names of some of the basic types

TCS_TYPE_NAME(bool);
TCS_TYPE_NAME(char);
TCS_TYPE_NAME(unsigned char);
TCS_TYPE_NAME(int);
TCS_TYPE_NAME(unsigned int);
TCS_TYPE_NAME(float);
TCS_TYPE_NAME(double);
TCS_TYPE_NAME(std::string);
