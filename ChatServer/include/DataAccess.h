#pragma once
#include<vector>
#include<string>

#include "Message.h"
#include "Session.h"
#include "UserData.h"
#include "ChatRoom.h"
#include "SimpleCache.h"

class DataAccess {
public:
	static UserData get_user_data(std::string user_id);
	static void write_user_data(UserData& user_data);
	static Session get_session_data(std::string session_id);
	static void update_session_chatroom_id(std::string session_id, std::string chatroom_id);
	static std::string write_chatroom_data(std::string chatroom_id, std::string admin_user_id);
	static std::string write_message(Message& m);
	static ChatRoom get_chatroom_data(std::string chatroom_id);
	static std::string write_session_data(std::string user_id);
	static std::vector<Message> get_latest_messages(std::string chatroom_id, std::time_t latest_time_stamp);
	static void delete_session_data(std::string session_id);

	static void set_connection_string(std::string connection_string_in);
	static std::string get_connection_string();
	static std::string connection_string;
private: 
	static SimpleCache<ChatRoom> chatroom_cache;

};