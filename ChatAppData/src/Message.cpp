#include <iostream>

#include "delimiters.h"
#include "Message.h"

const std::string Message::primary_key = "message_id";

std::string Message::message_to_string() const {
	//const std::time_t t_c = std::chrono::system_clock::to_time_t(this->time_stamp);
	std::stringstream str;
	str << this->user_id << " [" << std::put_time(std::localtime(&(this->time_stamp)), "%F %T.") << "]> " << this->content;
	return str.str();
}
std::string Message::message_to_store() const {
	std::stringstream str;
	str << this->user_id << "|" << this->time_stamp << "|" << this->content;
	return str.str();
}

Message Message::parse_body(std::string body) {
	std::vector<std::string> strs;
	//boost::split(strs, body, boost::is_any_of("|"));
	strs = util::parse_input(body, delimiters::internal::delimiter);
	if (strs.size() == 2) {
		Message m{ "", strs[0], ""};
		m.time_stamp = std::stoul(strs[1]);
		return m;
	}
	else {
		return Message{ strs[0],strs[1], strs[2] };
	}
}

std::string Message::get_session_id() {
	return session_id;
}

void Message::set_chatroom_id(std::string chatroom_id)
{
	this->chatroom_id = chatroom_id;
}

Message::Message(db_record_type message_record) : time_stamp(0) {
	if (message_record.contains("user_id")    and !message_record["user_id"].empty())
		user_id = message_record["user_id"];
	if (message_record.contains("content")    and !message_record["content"].empty())
		content = message_record["content"];
	if (message_record.contains("time_stamp") and !message_record["time_stamp"].empty()) {
		time_stamp = std::stoull(message_record["time_stamp"]);
	}
		
}