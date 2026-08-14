#pragma once

#include<string>
#include<chrono>

#include "util.h"

struct Session {
	std::string user_id;
	std::string session_id;
	//TODO timestamp
	static const std::string primary_key;
	static const std::string table_name;

	std::string current_chat_room_id;
	Session(db_record_type session_record);
};
