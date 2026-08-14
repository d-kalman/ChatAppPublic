#pragma once

#include <memory>
#include <pqxx/pqxx>

#include "util.h"

#include "IDatabaseAccessor.h"


class PostgreSQLConnector : public IDatabaseAccessor {
public:
	//Connection
	void connect(std::string connection_parameter) override;
	void close() override;
	
	//Data handling
	db_record_type read(std::string table_name, std::string id) override;
	void write(std::string table_name, db_record_type data) override;
	void delete_record(std::string table_name, std::string id) override;
	void execute_custom_query(std::string query) override;
	std::vector<db_record_type> read_by_ref(std::string table_name, std::string ref_field_name, std::string ref_field_value, std::string constraint) override;

	~PostgreSQLConnector() = default;
private:
	std::unique_ptr<pqxx::connection> db_connection;
	std::string get_table_primary_key_name(std::string table_name);
};
