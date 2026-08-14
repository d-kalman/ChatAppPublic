#include <string_view>

#include "PostgreSQLConnector.h"
#include "UserData.h"
#include "Session.h"
#include "ChatRoom.h"

void PostgreSQLConnector::connect(std::string connection_parameter){
	db_connection = std::make_unique<pqxx::connection>(connection_parameter);
}

db_record_type PostgreSQLConnector::read(std::string table_name, std::string primary_id)
{
	std::string primary_key_name = get_table_primary_key_name(table_name);
	std::string query = "SELECT * FROM " + table_name + " WHERE " + primary_key_name + "= '" + primary_id + "'";
	pqxx::work w(*db_connection);
	pqxx::result rows = w.exec(query);
	db_record_type record;
	for (auto row : rows) {
		for (auto field : row) {
			record[std::string(field.name())] = field.view();
		}
	}
	return record;
}

void PostgreSQLConnector::delete_record(std::string table_name, std::string primary_id) {
	std::string primary_key_name = get_table_primary_key_name(table_name);
	std::string query = "DELETE FROM " + table_name + " WHERE " + primary_key_name + "= '" + primary_id + "'";
	pqxx::work w(*db_connection);
	pqxx::result rows = w.exec(query);
	w.commit();
	return;
}

void PostgreSQLConnector::write(std::string table_name, db_record_type data)
{
	pqxx::work w(*db_connection);
	std::vector<std::string> field_names;
	std::vector<std::string> values;
	for (auto& [key, value] : data) {
		field_names.push_back(key);
		values.push_back(value);
	}
	std::string query = "INSERT INTO " + table_name + " (";
	std::string fields = "";
	for (auto& val : field_names) {
		fields += val + ",";
	}
	size_t end = fields.length() - 1;
	fields[end] = ')';
	query = query + fields + " VALUES (";
	fields = "";
	for (auto& val : values) {
		fields += val + ",";
	}
	end = fields.length() - 1;
	fields[end] = ')';
	query = query + fields + ";";
	w.exec(query);
	w.commit();
}

void PostgreSQLConnector::close() {
	
}

std::string PostgreSQLConnector::get_table_primary_key_name(std::string table_name)
{
	if (table_name == "user_data")
		return UserData::primary_key;
	if (table_name == "session_data")
		return Session::primary_key;
	if (table_name == "chatroom_data")
		return ChatRoom::primary_key;
	if (table_name == "message_data")
		return Message::primary_key;
	return "id";
}

void PostgreSQLConnector::execute_custom_query(std::string query) {
	pqxx::work w(*db_connection);
	w.exec(query);
	w.commit();
	return;
}

std::vector<db_record_type> PostgreSQLConnector::read_by_ref(std::string table_name, std::string ref_field_name, std::string ref_field_value, std::string constraint)
{
	std::vector<db_record_type> result;
	std::string query = "SELECT * FROM " + table_name + " WHERE " + ref_field_name + "= '" + ref_field_value + "'" + " AND " + constraint;
	pqxx::work w(*db_connection);
	pqxx::result rows = w.exec(query);
	for (auto row : rows) {
		db_record_type record;
		for (auto field : row) {
			record[std::string(field.name())] = field.view();
		}
		result.push_back(record);
	}
	return result;
}
