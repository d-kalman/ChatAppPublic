#pragma once
#include "GUI.h"
#include <curses.h>
#include <mutex>
class GUIImplementation : public GUI {
public:
	void print_messages(std::vector<Message> messages) override;
	void print_to_control_field(std::string result) override;
	void print_to_header_field(std::string header_text) override;
	void print_message_from_string(std::string message) override;
	std::string get_from_input_field() override;
	void refresh_message_window() override;
	GUIImplementation();
	~GUIImplementation();
private:
	void initialize() override;
	void cleanup() override;
	int last_message_line = 1;
	WINDOW* input_box;
	WINDOW* input_field;
	WINDOW* messages_box;
	WINDOW* messages_field;
	WINDOW* header_box;
	WINDOW* header_field;
	WINDOW* control_box;
	WINDOW* control_field;
	std::mutex gui_control_mutex;
};