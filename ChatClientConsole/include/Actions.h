#pragma once
//Contains common building blocks for commands
#include <string>

class Actions {
public:
	static bool request_session_delete(std::string session_id);
};