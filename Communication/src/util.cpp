#include "util.h"
#include <iomanip>
#include <sstream>
#include <iostream>
#include <openssl/sha.h>
#include <json\json.h>
#include "Message.h"

template std::vector<Message> util::parse_json_list(std::string json_text);
//template Message util::parse_json_object(std::string json_text);

std::vector<std::string> util::parse_input(const std::string& user_input, char delimiter) {
	std::vector<std::string> strs;
	
	std::stringstream str_stream(user_input);
	std::string element;

	while (getline(str_stream, element, delimiter)) {
		strs.push_back(element);
	}

	return strs;
}

std::string util::hash_password(std::string& password) {
	unsigned char hash[SHA256_DIGEST_LENGTH];
	SHA256_CTX sha256;
	SHA256_Init(&sha256);
	SHA256_Update(&sha256, password.c_str(), password.size());
	SHA256_Final(hash, &sha256);
	std::stringstream ss;
	for (int i = 0; i < SHA256_DIGEST_LENGTH; i++)
	{
		ss << std::hex << std::setw(2) << std::setfill('0') << (int)hash[i];
	}
	return ss.str();
}
std::string convert_to_db_string(std::string str) {
	return "'" + str + "'";
}

std::string convert_to_db_string(long long val) {
	return std::to_string(val);
}

//template<typename T>
//T util::parse_json_object(std::string json_text) {
//	T t;
//	const int rawJsonLength = static_cast<int>(json_text.length());
//	Json::Value root;
//	JSONCPP_STRING err;
//	Json::CharReaderBuilder builder;
//	const std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
//	if (!reader->parse(json_text.c_str(), json_text.c_str() + rawJsonLength, &root,
//		&err)) {
//		std::cout << "error: " << err << std::endl;
//	}
//	return t;
//}

template<typename T>
std::vector<T> util::parse_json_list(std::string json_text) {
	std::vector<T> object_list;
	const int rawJsonLength = static_cast<int>(json_text.length());
	Json::Value root;
	JSONCPP_STRING err;
	Json::CharReaderBuilder builder;
	const std::unique_ptr<Json::CharReader> reader(builder.newCharReader());
	if (!reader->parse(json_text.c_str(), json_text.c_str() + rawJsonLength, &root, &err)) {
		std::cout << "error: " << err << std::endl;
	}
	for (Json::Value::ArrayIndex i = 0; i != root.size(); i++) {
		auto members = root[i].getMemberNames();
		db_record_type object;
		for (auto member : members) {
			object.insert({ member, root[i][member].asString() });
		}
		T t{ object };
		object_list.push_back(t);
	}
	return object_list;
}

