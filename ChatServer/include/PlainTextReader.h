#pragma once

#include<fstream>
#include<iostream>
#include<string>

#include <boost\algorithm\string.hpp>

#include "IDatabaseAccessor.h"
#include "util.h"

class PlainTextReader : public IDatabaseAccessor {
public:
	[[deprecated("Use Postgre instead")]]
	PlainTextReader() = default;
	void connect(std::string table_name) override;
	db_record_type read(std::string table_name, std::string id) override;
	void write(std::string table_name, db_record_type data) override;
	void close() override;
	std::vector<std::string> parse_data(std::string& data);
	void execute_custom_query(std::string query) override;
	std::vector<db_record_type> read_by_ref(std::string table_name, std::string ref_field_name, std::string ref_field_value, std::string constraint) override;
	void delete_record(std::string table_name, std::string id) override;

private:
	std::fstream user_data_file;
};