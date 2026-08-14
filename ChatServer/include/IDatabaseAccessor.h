#pragma once

#include <string>
#include <unordered_map>
#include <memory>

#include "util.h"

class IDatabaseAccessor {
public:
	virtual void connect(std::string connection_parameter) = 0;
	virtual void close() = 0;
	
	virtual db_record_type read(std::string table_name, std::string id) = 0;
	virtual void write(std::string table_name, db_record_type data) = 0;
	virtual void delete_record(std::string table_name, std::string id) = 0;
	virtual void execute_custom_query(std::string query) = 0;
	virtual std::vector<db_record_type> read_by_ref(std::string table_name, std::string ref_field_name, std::string ref_field_value, std::string constraint) = 0;

	virtual ~IDatabaseAccessor() = default;
};

class DataBaseConnectionFactory {
public:
	template <typename T>
	static std::unique_ptr<IDatabaseAccessor> connection_factory(){
		return std::make_unique<T>();
	};
};