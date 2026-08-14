#include "UserData.h"
#include "util.h"
#include "delimiters.h"

const std::string UserData::primary_key = "user_id";

UserData UserData::parse(std::string body)
{
	std::vector<std::string> strs;
	//boost::split(strs, body, boost::is_any_of("|"));
	strs = util::parse_input(body, delimiters::internal::delimiter);
	return UserData{ strs[0], strs[1] };
}

//Converts data for uniform handling by the DB query
//Necessary because Postgre needs strings in single quotes
db_record_type UserData::to_record()
{

	return db_record_type {{"user_id", "'" + user_id + "'"}, { "hash_password", "'" + hash_password + "'" }};
}

UserData::UserData(db_record_type user_record) {
	if (user_record.contains("user_id") and !user_record["user_id"].empty())
		user_id = user_record["user_id"];
	if (user_record.contains("hash_password") and !user_record["hash_password"].empty())
		hash_password = user_record["hash_password"];
}
