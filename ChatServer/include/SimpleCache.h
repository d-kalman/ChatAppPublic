#pragma once

#include <string>
#include <unordered_map>

template<typename T>
class SimpleCache {
	T get_element_by_id(std::string id);
	void update_element(std::string id, std::string field, std::string value);
	std::unordered_map<std::string, T> cache;
};