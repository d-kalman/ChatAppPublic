#include "Commands.h"

#include <set>
#include <iostream>
#include <cpr/cpr.h>

#include "util.h"
#include "Message.h"
#include "Actions.h"

//Explicit instantiation
template std::vector<Message>  util::parse_json_list(std::string json_text);

LoginCommand::LoginCommand(std::vector<std::string>& input_tokens, UserSession* context) : ICommand{ "login" , input_tokens }, context{ context } {}

std::string LoginCommand::validate_input()
{
	if (!(input_tokens.size() == 3)) {
		//std::cout << "user id and password must be provided\n";
		//context->ui->print_to_control_field("user id and password must be provided\n");
		return "user id and password must be provided\n";
	}
	//Separator character not allowed
	if (input_tokens[1].find('|') != std::string::npos) {
		//std::cout << "Character '|' is not allowed in username\n";
		//context->ui->print_to_control_field("Character '|' is not allowed in username\n");
		return "Character '|' is not allowed in username\n";
	}
	return "";
}

Result LoginCommand::execute()
{
	std::string user_id = input_tokens[1];
	std::string hashed_pwd = util::hash_password(input_tokens[2]);
	std::cout << hashed_pwd << std::endl;
	cpr::Response r = cpr::Post(
		cpr::Url{ "localhost:8080/session" },
		cpr::Body{ user_id + "|" + hashed_pwd },
		cpr::Header{ {"Content-Type", "text/plain"} });
	std::string text = "";
	if (r.status_code == 200) {
		text = r.text;
		return Result{ text, true };
	}
	else {
		text = r.reason;
		return Result{ text, false };
	}
}

CreateUserCommand::CreateUserCommand(std::vector<std::string>& input_tokens, UserSession* context) : ICommand{ "create_user" , input_tokens }, context{ context } {}

std::string CreateUserCommand::validate_input()
{
	if (!(input_tokens.size() == 3)) {
		//std::cout << "user id and password must be provided\n";
		//context->ui->print_to_control_field("user id and password must be provided\n");
		return "user id and password must be provided\n";
	}
	if (input_tokens[1].find('|') != std::string::npos) {
		//std::cout << "Character '|' is not allowed in username\n";
		//context->ui->print_to_control_field("Character '|' is not allowed in username\n");
		return "Character '|' is not allowed in username\n";
	}
	return "";
}

Result CreateUserCommand::execute()
{
	std::string user_id = input_tokens[1];
	std::string hashed_pwd = util::hash_password(input_tokens[2]);
	cpr::Response r = cpr::Post(
		cpr::Url{"localhost:8080/user"},
		cpr::Body{ user_id + "|" + hashed_pwd},
		cpr::Header{ {"Content-Type", "text/plain"} });
	std::string text = "";
	if (r.status_code == 200) {
		text = r.reason;
		return Result{ text, true };
	}
	else {
		text = r.reason;
		return Result{ text, false };
	}
}

SendCommand::SendCommand(std::vector<std::string>& input_tokens, UserSession* context) : ICommand{ "send" , input_tokens }, context{ context }  {}

std::string SendCommand::validate_input()
{
	return "";
}

Result SendCommand::execute()
{
	std::string user_id = input_tokens[1]; //this should be some sort of session ID probably, not directly user_id
	std::string session_id = input_tokens[2]; //this should be some sort of session ID probably, not directly user_id
	std::string message = input_tokens[3];
	cpr::Response r = cpr::Post(
		cpr::Url{ "localhost:8080/message" },
		cpr::Body{ user_id + "|" + session_id + "|" + message},
		cpr::Header{ {"Content-Type", "text/plain"} });
	std::string text = "";
	if (r.status_code == 200) {
		text = r.text;
		time_t time_stamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		r = cpr::Get(
			cpr::Url{ "localhost:8080/message" },
			cpr::Body{ session_id + "|" + std::to_string(context->last_message_update) },
			cpr::Header{ {"Content-Type", "text/plain"} });
		if (r.status_code == 200) {
			context->last_message_update = time_stamp;
			std::vector<Message> latest_messages = util::parse_json_list<Message>(r.text);
			context->ui->print_messages(latest_messages);
		}
		return Result{ text, true };
	}
	else {
		text = r.reason;
		return Result{ text, false };
	}
}

ExitCommand::ExitCommand(std::vector<std::string>& input_tokens, UserSession* context = nullptr) : ICommand{ "exit" , input_tokens }, context{ context } {}

std::string ExitCommand::validate_input()
{
	return "";
}

Result ExitCommand::execute() {
	if (context != nullptr) {
		//TODO Implement in-direct logout
	}
	return Result{ "exit" };
}

LogoutCommand::LogoutCommand(std::vector<std::string>& input_tokens, UserSession* context) : ICommand{ "logout" , input_tokens }, context{ context } {}

std::string LogoutCommand::validate_input()
{
	return "";
}

Result LogoutCommand::execute() {
	std::string session_id = context->session_id;
	bool successful = Actions::request_session_delete(session_id);
	if (successful) {
		return Result{ "logout successful", true };
	}
	else {
		return Result{ "logout unsuccessful", false };
	}
}

CreateChatRoomCommand::CreateChatRoomCommand(std::vector<std::string>& input_tokens, UserSession* context) : ICommand{ "create_chatroom" , input_tokens }, context{ context } {};

std::string CreateChatRoomCommand::validate_input()
{
	return "";
}

Result CreateChatRoomCommand::execute()
{
	std::string chatroom_id = input_tokens[1];
	std::string session_id = context->session_id;
	cpr::Response r = cpr::Post(
		cpr::Url{ "localhost:8080/chatroom" },
		cpr::Body{ chatroom_id + "|" + session_id },
		cpr::Header{ {"Content-Type", "text/plain"} });
	std::string text = "";
	if (r.status_code == 200) {
		text = r.reason;
		context->chatroom_id = chatroom_id;
		return Result{ text, true };
	}
	else {
		text = r.reason;
		return Result{ text, false };
	}
}

JoinChatRoomCommand::JoinChatRoomCommand(std::vector<std::string>& input_tokens, UserSession* context) : ICommand{ "join_chatroom" , input_tokens}, context{context} {};

std::string JoinChatRoomCommand::validate_input()
{
	return "";
}

Result JoinChatRoomCommand::execute()
{
	std::string chatroom_id = input_tokens[1];
	std::string session_id = context->session_id;
	cpr::Response r = cpr::Put(
		cpr::Url{ "localhost:8080/session" },
		cpr::Body{ chatroom_id + "|" + session_id },
		cpr::Header{ {"Content-Type", "text/plain"} });
	std::string text = "";
	if (r.status_code == 200) {
		text = r.reason;
		time_t time_stamp = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
		context->chatroom_id = chatroom_id;
		r = cpr::Get(
			cpr::Url{ "localhost:8080/message" },
			//Receiving all the messages of the chatroom dating back to epoch + 1
			cpr::Body{ session_id + "|" + std::to_string(1)},
			cpr::Header{ {"Content-Type", "text/plain"} });
		if (r.status_code == 200) {
			context->last_message_update = time_stamp;
			std::vector<Message> latest_messages = util::parse_json_list<Message>(r.text);
			context->ui->print_messages(latest_messages);
		}
		context->ui->print_to_header_field("ChatApplication - " + chatroom_id);
		return Result{ text, true };
	}
	else {
		text = r.reason;
		return Result{ text, false };
	}
}

//Creates a command object based on the command type and validates it.
//Returns nullptr if command unknown or invalid
std::unique_ptr<ICommand> CommandFactory::command_factory(std::vector<std::string>& input_tokens, UserSession* context) {
	std::string name = input_tokens[0];
	std::unique_ptr<ICommand> command;
	if (name == "login") {
		command = std::make_unique<LoginCommand>(input_tokens, context);
	}
	else if (name == "logout") {
		command = std::make_unique<LogoutCommand>(input_tokens, context);
	}
	else if (name == "create_user") {
		command = std::make_unique<CreateUserCommand>(input_tokens, context);
	}
	else if (name == "send") {
		command = std::make_unique<SendCommand>(input_tokens, context);
	}
	else if (name == "exit") {
		command = std::make_unique<ExitCommand>(input_tokens, context);
	}
	else if (name == "create_chatroom") {
		command = std::make_unique<CreateChatRoomCommand>(input_tokens, context);
	}
	else if (name == "join_chatroom") {
		command = std::make_unique<JoinChatRoomCommand>(input_tokens, context);
	}
	else {
		return nullptr;
	}
	return command;
};
