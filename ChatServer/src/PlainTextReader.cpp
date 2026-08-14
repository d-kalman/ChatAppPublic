#include "PlainTextReader.h"
#include "util.h"
#include "delimiters.h"

void PlainTextReader::connect(std::string connection_parameter)
{
    user_data_file = std::fstream(connection_parameter + ".txt", std::fstream::in | std::fstream::out | std::fstream::app);
}

db_record_type PlainTextReader::read(std::string table_name, std::string id = "")
{
    connect(table_name);
    std::vector<std::string> result;
    if (user_data_file.is_open())
    {
        std::string line;
        while (std::getline(user_data_file, line))
        {
            std::vector<std::string> record = parse_data(line);
            if (record[0] != id)
                continue;
            else {
                result = record;
                break;
            }
        }
    }
    close();
    db_record_type data_record;
    return data_record;
}
[[deprecated]]
void PlainTextReader::write(std::string table_name, db_record_type data)
{
    connect(table_name);
    if (user_data_file.is_open())
    {
        user_data_file << data["user_id"] << std::endl;
    }
    close();
}

void PlainTextReader::close()
{
	user_data_file.close();
}

std::vector<std::string> PlainTextReader::parse_data(std::string& data)
{
    std::vector<std::string> result;
    /*boost::split(result, data, boost::is_any_of("|")); */
    result = util::parse_input(data, delimiters::internal::delimiter);
    return result;
}
void PlainTextReader::execute_custom_query(std::string query) { return; };
std::vector<db_record_type> PlainTextReader::read_by_ref(std::string table_name, std::string ref_field_name, std::string ref_field_value, std::string constraint)
{
    std::vector<db_record_type> result;
    return result;
}
void PlainTextReader::delete_record(std::string table_name, std::string id) {
    return;
}
