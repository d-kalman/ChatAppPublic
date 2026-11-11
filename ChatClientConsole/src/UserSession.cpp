#include <iostream>
#include <thread>
#include <chrono>

#include <cpr\cpr.h>

#include "util.h"
#include "delimiters.h"
#include "UserSession.h"
#include "Commands.h"
#include "Message.h"
#include "client_util.h"

//Explicit instantiation
template std::vector<Message> util::parse_json_list(std::string json_text);

void UserSession::authenticate(Result* result) {
	if (result->is_successful) {
		is_authenticated = true;
		std::size_t found = result->result.find_first_of(delimiters::internal::delimiter);
		user_id = result->result.substr(0, found);
		session_id = result->result.substr(found + 1, result->result.length() - (found + 1));
	}
	return;
}

void UserSession::get_latest_messages() {
	std::lock_guard<std::mutex> guard(get_latest_messages_mutex);
	cpr::Response r = cpr::Get(
		cpr::Url{ "localhost:8080/message" },
		cpr::Body{ session_id + delimiters::internal::delimiter + std::to_string(last_message_update) },
		cpr::Header{ {"Content-Type", "text/plain"} });
	if (r.status_code == 200) {
		last_message_update = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		std::vector<Message> latest_messages = util::parse_json_list<Message>(r.text);
		ui->print_messages(latest_messages);
	}
}

void UserSession::get_latest_messages_on_thread() {
	while (!session_ended && chatroom_id != "") {
		std::this_thread::sleep_for(std::chrono::milliseconds(2000));
		get_latest_messages();
	}
}

void UserSession::terminate() {
	session_ended = true;
	ui->print_to_control_field("Session ended");
	message_update_thread.join();
}

void UserSession::run(std::shared_ptr<GUI> client_ui) {
	std::string user_input = "";
	ui = client_ui;
	message_client = std::make_unique<MessageClient>("localhost", 8080); //TODO: url, port available on ConsoleClient level
	bool end_user_input = false;
	message_update_thread = std::thread{ &UserSession::get_latest_messages_on_thread, this };
	while (!end_user_input) {
		user_input = ui->get_from_input_field();
		//Switching between message and control mode
		if (user_input == "send_on") {
			is_message_mode = true;
			ui->print_to_control_field("Message mode");
			continue;
		}
		else if (is_message_mode and user_input == "send_off") {
			is_message_mode = false;
			ui->print_to_control_field("Command mode");
			continue;
		}
		std::vector<std::string> input_tokens;
		if (is_message_mode) {
			input_tokens.push_back("send");
			input_tokens.push_back(user_id);
			input_tokens.push_back(session_id);
			input_tokens.push_back(user_input);
		}
		else {
			input_tokens = util::parse_input(user_input, ' ');
		}
		//input_tokens[0] is the command
		client_util::is_command_allowed(input_tokens[0], UserSession::allowed_commands);

		//Create command from input
		bool command_allowed = true;
		std::unique_ptr<ICommand> command = CommandFactory::command_factory(input_tokens, this);
		if (command == nullptr) {
			ui->print_to_control_field("Invalid command!");
			continue;
		}

		//validate input based on command type
		std::string validation_result = command->validate_input();
		if (validation_result != "") {
			ui->print_to_control_field(validation_result);
		} else {
			if (command->get_type() == "logout") {
				command->execute();
				terminate();
				ui->print_to_control_field("Logout successful");
				end_user_input = true;
			}
			else if (command->get_type() == "exit") {
				command->execute();
				terminate();
				end_user_input = true;
				this->exit_requested = true;
			}
			else if (command_allowed) {
				Result result = command->execute();
				if (command->get_type() == "send") {
					get_latest_messages();
					ui->refresh_message_window();
				}
				else {
					ui->print_to_control_field(result.result);
				}
			}
		}
	}
}