#pragma once

#include <chrono>
#include <string>
#include "util.h"
class Message {
public:
	Message(std::string user_id,std::string session_id, std::string content) : 
		user_id(user_id), 
		session_id(session_id), 
		content(content),
		time_stamp(0){};

	Message(db_record_type message_record);
	//Message(std::string user_id, std::string content) : user_id(user_id), content(content), time_stamp(std::chrono::system_clock::now()) {};
	std::string message_to_string() const;
	std::string message_to_store() const;
	std::string get_session_id();
	void set_chatroom_id(std::string chatroom_id);
	static Message parse_body(std::string body);
	void set_timestamp() { time_stamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now()); };
	static const std::string primary_key;
	//std::chrono::time_point<std::chrono::system_clock> time_stamp;
	std::time_t time_stamp;
	std::string content;
	std::string user_id;
	std::string session_id;
	std::string chatroom_id;
	static std::vector<Message> parse_get_message_response(std::string message_response_json);
};
//std::ostream& operator << (std::ostream& os, const Message& message) {
//	os << message.message_to_string();
//	return os;
//}