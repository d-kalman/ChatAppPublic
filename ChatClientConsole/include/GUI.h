#pragma once

#include <memory>
#include <vector>

#include "Message.h"
class GUI {
public:
	static std::unique_ptr<GUI> gui_factory();
	//Takes the control in an infinite while loop
	virtual std::string get_from_input_field() = 0;
	virtual void print_messages(std::vector<Message> messages) = 0;
	virtual void print_to_control_field(std::string result) = 0;
	virtual void print_to_header_field(std::string result) = 0;
	virtual void print_message_from_string(std::string sent_message) = 0;
	virtual void refresh_message_window() = 0;
	virtual ~GUI() = default;
private:
	virtual void initialize() = 0;
	virtual void cleanup() = 0;
};