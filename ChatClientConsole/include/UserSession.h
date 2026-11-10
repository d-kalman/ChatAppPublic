#pragma once

#include <string>
#include <vector>
#include <set>
#include <memory>
#include <thread>
#include <mutex>
#include "ICommand.h"

#include "MessageClient.h"
#include "GUI.h"

class UserSession {
public:
	//Takes control of the input and process it
	void run(std::shared_ptr<GUI> ui);
	void authenticate(Result* result);
	bool is_authenticated = false;
	bool is_message_mode = false;
	bool exit_requested = false;
	void get_latest_messages();
	void get_latest_messages_on_thread();
	static inline const std::set<std::string> allowed_commands {
		"logout",
		"exit",
		"send",
		"join_chatroom",
		"create_chatroom"
	};
	std::string user_id;
	std::string session_id;
	std::string chatroom_id;
	std::time_t last_message_update;
	std::shared_ptr<GUI> ui;
	std::unique_ptr<MessageClient> message_client;
private:
	void terminate();
	bool session_ended = false;
	std::thread message_update_thread;
	std::mutex get_latest_messages_mutex;
};