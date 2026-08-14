#pragma once

#include <vector>
#include <string>

#include "UserSession.h"
#include "ICommand.h"

class LoginCommand : public ICommand {
public:
	LoginCommand(std::vector<std::string>& input_tokens, UserSession* context);
	std::string validate_input() override;
	Result execute() override;
private:
	UserSession* context;
};

class CreateUserCommand : public ICommand {
public:
	CreateUserCommand(std::vector<std::string>& input_tokens, UserSession* context);
	std::string validate_input() override;
	Result execute() override;
private:
	UserSession* context;
};

class SendCommand : public ICommand {
public:
	SendCommand(std::vector<std::string>& input_tokens, UserSession* context);
	std::string validate_input() override;
	Result execute() override;
private:
	UserSession* context;
};

class ExitCommand : public ICommand {
public:
	ExitCommand(std::vector<std::string>& input_tokens, UserSession* context);
	std::string validate_input() override;
	Result execute() override;
private:
	UserSession* context;
};

class LogoutCommand : public ICommand {
public:
	LogoutCommand(std::vector<std::string>& input_tokens, UserSession* context);
	std::string validate_input() override;
	Result execute() override;
private:
	UserSession* context;
};

class CreateChatRoomCommand : public ICommand {
public:
	CreateChatRoomCommand(std::vector<std::string>& input_tokens, UserSession* context);
	std::string validate_input() override;
	Result execute() override;
private:
	UserSession* context;
};

class JoinChatRoomCommand : public ICommand {
public:
	JoinChatRoomCommand(std::vector<std::string>& input_tokens, UserSession* context);
	std::string validate_input() override;
	Result execute() override;
private:
	UserSession* context;
};

class CommandFactory {
public:
	static std::unique_ptr<ICommand> command_factory(std::vector<std::string>& input_tokens, UserSession* context = nullptr);
};

