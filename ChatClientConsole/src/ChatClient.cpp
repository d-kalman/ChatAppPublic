#include "ChatClient.h"

#include <iostream>
#include <cpr/cpr.h>

#include "util.h"
#include "delimiters.h"

#include "Commands.h"
#include "GUI.h"
#include "client_util.h"

void ConsoleClient::read_settings() {
	hostname = "localhost";
	port = "8080";
	return;
}

void ConsoleClient::configure() {
	read_settings();
	return;
}

bool ConsoleClient::validate_command(std::string& command) {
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

void ConsoleClient::run() {
	std::string user_input = "";
	std::shared_ptr<GUI> ui = GUI::gui_factory();
	while (!exit_requested) {
		user_input = ui->get_from_input_field();
		std::vector<std::string> input_tokens = util::parse_input(user_input, delimiters::command::delimiter);
		if(!client_util::is_command_allowed(input_tokens[0], ConsoleClient::allowed_commands)){
			ui->print_to_control_field("Command not known or unusable in this context\n");
			continue;
		}

		std::unique_ptr<ICommand> command = CommandFactory::command_factory(input_tokens);
		if (command != nullptr) {
			//Validate input
			std::string validation_result = command->validate_input();
			if (validation_result != "") {
				ui->print_to_control_field(validation_result);
			}
			else {
				//Creation of user
				if (command->get_type() == "create_user") {
					Result result = command->execute();
					ui->print_to_control_field(result.result);
				}
				//Logging in, getting into user session
				else if (command->get_type() == "login") {
					session = std::make_shared<UserSession>();
					Result result = command->execute();
					session->authenticate(&result);
					if (session->is_authenticated) {
						//Takes control of input handling
						ui->print_to_control_field("Login successful");
						session->run(ui);

						//End if complete exit requested
						//Loop back, if only logged out
						if (session->exit_requested) {
							exit_requested = true;
						}
					}
					else {
						std::cout << "user authentication failed, try different user\n";
					}
				}
				else if (command->get_type() == "exit") {
					exit_requested = true;
				}
			}
		}
	}
}
int main() {
	ConsoleClient client;
	client.configure();
	client.run();	
	return 0;
}