#include "client_util.h"

bool client_util::is_command_allowed(const std::string& command, const std::set<std::string>& allowed_commands)
{
	if (!(allowed_commands.contains(command))) {
		std::cout << "Unknown command\n";
		std::cout << "Allowed commands are ";
		for (auto& cmd : allowed_commands) {
			std::cout << cmd << ", ";
		}
		std::cout << std::endl;
		return false;
	}
    return true;
}
