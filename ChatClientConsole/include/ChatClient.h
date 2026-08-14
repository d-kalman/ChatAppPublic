#pragma once

#include <string>
#include <set>

#include "UserSession.h"

class ConsoleClient {
public:
	void run();
	void configure();
	void read_settings();
	bool validate_command(std::string& command);
	bool exit_requested = false;

private:
	std::string hostname;
	std::string port;
	std::shared_ptr<UserSession> session;
	static inline const std::set<std::string> allowed_commands { //The inline is for convenience, not fully correct
		"login",
		"exit",
		"create_user"
	};
};