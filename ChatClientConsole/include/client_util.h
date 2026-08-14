#pragma once

#include <string>
#include <set>
#include <iostream>

namespace client_util {
	//TODO: should print to the UI instead of cout
	bool is_command_allowed(const std::string& command, const std::set<std::string>& allowed_commands);
}
