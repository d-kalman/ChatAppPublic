#pragma once

#include <string>
#include <vector>

struct Result {
	Result(std::string result_string, bool successful = true) : result(result_string), is_successful(successful) {};
	std::string result;
	bool is_successful;
};

class ICommand {
public:
	ICommand(std::string command, std::vector<std::string> input_tokens) : name(command), input_tokens(input_tokens) {};
	//Returns error reason if fails and empty string if successful.
	virtual std::string validate_input() = 0;
	virtual Result execute() = 0;
	std::string get_type() { return name; };
protected:
	std::string name;
	std::vector<std::string> input_tokens;
};