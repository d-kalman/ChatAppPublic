#pragma once

#include <string>
#include <vector>

#include "util.h"

struct UserData {

	UserData(std::string user_id, std::string hash_password) : user_id(user_id), hash_password(hash_password) {};
	UserData(db_record_type user_record);
	std::string user_id;
	std::string hash_password;
	static UserData parse(std::string body);
	static const std::string primary_key;
	db_record_type to_record();
};