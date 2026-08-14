#include <boost/uuid/uuid.hpp>
#include <boost/uuid/uuid_generators.hpp>
#include <boost/uuid/uuid_io.hpp>

#include <regex>

#include "util.h"

#include "DataAccess.h"
#include "PlainTextReader.h"
#include "PostgreSQLConnector.h"

#include "IDatabaseAccessor.h"
#include "SimpleCache.h"

std::string DataAccess::connection_string = "";
SimpleCache<ChatRoom> DataAccess::chatroom_cache = SimpleCache<ChatRoom>();

using data_handler_type = PostgreSQLConnector;
UserData DataAccess::get_user_data(std::string user_id)
{
	std::unique_ptr<IDatabaseAccessor> reader = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	reader->connect(connection_string);
	db_record_type user_record = reader->read("user_data", user_id);
	return UserData{ user_record };
}

void DataAccess::write_user_data(UserData& user_data)
{
	std::unique_ptr<IDatabaseAccessor> reader = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	reader->connect(connection_string);
	db_record_type user_record = user_data.to_record();
	reader->write("user_data", user_record);
	return;
}

std::string DataAccess::write_session_data(std::string user_id) {
	std::unique_ptr<IDatabaseAccessor> writer = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	writer->connect(connection_string);
	std::stringstream str_s;
	str_s << boost::uuids::random_generator()();

	std::string session_id = str_s.str();
	std::time_t time_stamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
	db_record_type session_record { {"user_id", "'" + user_id + "'"}, {"session_id", "'" + session_id + "'"}, {"time_stamp", std::to_string(time_stamp)} };
	writer->write("session_data", session_record); //TODO harcoded chatroom id
	return session_id;
}

std::vector<Message> DataAccess::get_latest_messages(std::string chatroom_id, std::time_t latest_time_stamp)
{
	std::vector<Message> messages;
	std::unique_ptr<IDatabaseAccessor> reader = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	reader->connect(connection_string);
	std::vector<db_record_type> message_records = reader->read_by_ref("message_data", "chatroom_id", chatroom_id, " time_stamp > " + std::to_string(latest_time_stamp));
	for (auto msg : message_records) {
		messages.emplace_back( msg );
	}
	return messages;
}

void DataAccess::delete_session_data(std::string session_id)
{
	std::unique_ptr<IDatabaseAccessor> reader = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	reader->connect(connection_string);
	reader->delete_record(Session::table_name, session_id);
	return;
}

Session DataAccess::get_session_data(std::string session_id) {
	std::unique_ptr<IDatabaseAccessor> reader = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	reader->connect(connection_string);
	auto session_record = reader->read("session_data", session_id);
	return Session{ session_record};
}

void DataAccess::update_session_chatroom_id(std::string session_id, std::string chatroom_id) {
	std::unique_ptr<IDatabaseAccessor> writer = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	writer->connect(connection_string);
	std::string query = "UPDATE session_data SET current_chatroom_id = '" + chatroom_id + "'" + " WHERE session_id = '" + session_id + "';";
	writer->execute_custom_query(query);
}

std::string DataAccess::write_chatroom_data(std::string chatroom_id, std::string admin_user_id) {
	std::unique_ptr<IDatabaseAccessor> writer = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	db_record_type chatroom_record{ {"chatroom_id", "'" + chatroom_id + "'"}, {"admin_id", "'" + admin_user_id + "'"} };
	writer->connect(connection_string);
	writer->write("chatroom_data", chatroom_record);

	return chatroom_id;
}

std::string DataAccess::write_message(Message& m) {
	std::unique_ptr<IDatabaseAccessor> writer = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	writer->connect(connection_string);
	m.set_timestamp();
	std::stringstream str_s;
	str_s << boost::uuids::random_generator()();

	std::string message_id = str_s.str();
	std::regex to_escape("\'|\"");
	m.content = std::regex_replace(m.content, to_escape, "\\$&");
	db_record_type message_record {
									{"chatroom_id", "'" + m.chatroom_id + "'"},
									{"user_id", "'" + m.user_id + "'"} ,
									{"content", "E'" + m.content + "'"} ,
									{"message_id", "'" + message_id + "'"},
									{"time_stamp", std::to_string(m.time_stamp)}
								  };
	writer->write("message_data", message_record);
	return message_id;
}

ChatRoom DataAccess::get_chatroom_data(std::string chatroom_id) {
	std::unique_ptr<IDatabaseAccessor> reader = DataBaseConnectionFactory::connection_factory<data_handler_type>();
	reader->connect(connection_string);
	db_record_type chatroom_record = reader->read("chatroom_data", chatroom_id);
	return ChatRoom{ chatroom_record };
}

void DataAccess::set_connection_string(std::string connection_string_in) {
	connection_string = connection_string_in;
}
std::string DataAccess::get_connection_string() {
	return connection_string;
}