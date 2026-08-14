#pragma once

#include <string>
#include <vector>

#include "util.h"
#include "Message.h"

class ChatRoom {
public:
	ChatRoom(std::string chatroom_id) : chatroom_id{ chatroom_id } {};
	ChatRoom(db_record_type chatroom_record);
	std::string chatroom_id;
	std::string admin_id;
	static const std::string primary_key;
private:
	std::string chatroom_title;
	
	std::vector<Message> messages;
	
};

class ChatRoomData {
public:
	ChatRoomData(std::string chatroom_id, std::string session_id) : chatroom{ ChatRoom{chatroom_id} }, session_id{ session_id } {};
	static ChatRoomData parse(std::string& body);
	std::string session_id;
	ChatRoom chatroom;
};