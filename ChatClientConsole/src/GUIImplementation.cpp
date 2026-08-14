#include <iostream>

#include "GUIImplementation.h"
void GUIImplementation::print_messages(std::vector<Message> messages)
{
	for (auto& msg : messages) {
		print_message_from_string(msg.message_to_string());
	}
	refresh_message_window();
}

void GUIImplementation::print_message_from_string(std::string sent_message) {
	int max_i, max_j;
	getmaxyx(messages_field, max_i, max_j);
	std::lock_guard<std::mutex> guard(gui_control_mutex);
	if (last_message_line > max_i - 1) {
		scroll(messages_field);
		mvwprintw(messages_field, max_i - 1, 1, sent_message.c_str());
	}
	else {
		mvwprintw(messages_field, last_message_line, 1, sent_message.c_str());
		++last_message_line;
	}
}

void GUIImplementation::refresh_message_window() {
	wrefresh(messages_field);
}

void GUIImplementation::print_to_control_field(std::string result) {
	std::lock_guard<std::mutex> guard(gui_control_mutex);
	werase(control_field);
	mvwprintw(control_field, 0, 0, result.c_str());
	wrefresh(control_field);
}

void GUIImplementation::print_to_header_field(std::string result) {
	std::lock_guard<std::mutex> guard(gui_control_mutex);
	werase(header_field);
	mvwprintw(header_field, 0, 0, result.c_str());
	wrefresh(header_field);
}

GUIImplementation::GUIImplementation() {
	initialize();
}
GUIImplementation::~GUIImplementation() {
	cleanup();
}
void GUIImplementation::initialize() {
	initscr();
	//noecho();
	int y, x;
	getmaxyx(stdscr, y, x);

	//UI layout
	// empty_line
	//header_box
	//header_field
	//header_box
	//empty line
	//control_box
	//control_field
	//control_box
	//empty line
	//message_box
	//message_field
	//...
	//message_field
	//message_box
	//empty line
	//input_box
	//input_field
	//input_box
	header_box = newwin(3, 0.9 * x + 4, 1, 1); 
	header_field = newwin(1, 0.9 * x, 1 + 1, 1 + 1);
	control_box = newwin(3, 0.9 * x + 4, 1 + 3 + 1, 1);
	control_field = newwin(1, 0.9 * x, 1 + 3 + 1 + 1, 1 + 1);
	messages_box = newwin(0.4 * y + 4, 0.9 * x + 4, 1 + 3 + 1 + 1 + 3 + 1, 1);
	messages_field = newwin(0.4 * y, 0.9 * x, 1 + 3 + 1 + 1 + 3 + 1 + 1, 1 + 1);
	input_box = newwin(3, 0.9 * x + 4, 0.8 * y, 1);
	input_field = newwin(1, 0.9 * x, 0.8 * y + 1, 1 + 1);

	refresh();

	box(header_box, 0, 0);
	box(control_box, 0, 0);
	box(messages_box, 0, 0);
	box(input_box, 0, 0);

	wrefresh(header_box);
	wrefresh(control_box);
	wrefresh(messages_box);
	wrefresh(input_box);

	// print header
	mvwprintw(header_field, 0, 0, "ChatApplication");
	mvwprintw(control_field, 0, 0, "Welcome, use login <username> <password> for login");
	wrefresh(header_field);
	wrefresh(control_field);
	wrefresh(messages_field);
	wrefresh(input_field);

	scrollok(messages_field, true);
	idlok(messages_field, true);
}
void GUIImplementation::cleanup() {
	// deallocates memory and ends ncurses
	endwin();
}

std::string GUIImplementation::get_from_input_field()
{
	char buffer[200];
	mvwgetstr(input_field, 0, 1, buffer);
	werase(input_field);
	wrefresh(input_field);
	return std::string(buffer);
}