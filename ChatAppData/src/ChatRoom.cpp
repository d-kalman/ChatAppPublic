#include "ChatRoom.h"
#include "delimiters.h"
#include "util.h"

const std::string ChatRoom::primary_key = "chatroom_id";

ChatRoomData ChatRoomData::parse(std::string& body) {
	std::vector<std::string> strs;
	//boost::split(strs, body, boost::is_any_of("|"));
	strs = util::parse_input(body, delimiters::internal::delimiter);
	return ChatRoomData{ strs[0], strs[1] };
}

ChatRoom::ChatRoom(db_record_type chatroom_record)
{
	if (chatroom_record.contains("chatroom_id") and !chatroom_record["chatroom_id"].empty())
		chatroom_id = chatroom_record["chatroom_id"];
	if (chatroom_record.contains("admin_id") and !chatroom_record["admin_id"].empty())
		admin_id = chatroom_record["admin_id"];
	if (chatroom_record.contains("chatroom_title") and !chatroom_record["chatroom_title"].empty())
		chatroom_title = chatroom_record["chatroom_title"];
}
