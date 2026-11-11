#pragma once
#include <unordered_map>
#include <string>

//Type alias for readability
using db_record_type = std::unordered_map<std::string, std::string>;

namespace util {
	std::vector<std::string> parse_input(const std::string& user_input, char delimiter = ' ');
	std::string hash_password(std::string& password);
	std::string generate_uuid();
	std::string convert_to_db_string(std::string str);
	std::string convert_to_db_string(long long val);
	/*template<typename T>
	T parse_json_object(std::string json_text);*/
	template<typename T>
	std::vector<T> parse_json_list(std::string json_text);
}
