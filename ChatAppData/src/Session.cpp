#include "Session.h"

const std::string Session::primary_key = "session_id";
const std::string Session::table_name = "session_data";

Session::Session(db_record_type session_record)
{
	if (session_record.contains("session_id") and !session_record["session_id"].empty())
		session_id = session_record["session_id"];
	if (session_record.contains("user_id") and !session_record["user_id"].empty())
		user_id = session_record["user_id"];
	if (session_record.contains("current_chatroom_id") and !session_record["current_chatroom_id"].empty())
		current_chat_room_id = session_record["current_chatroom_id"];
}
