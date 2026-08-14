#pragma once

#include <iostream>
#include <memory>

#include "Router.h"

class Server {
public:
	void configure();
	void run();
private:
	std::string host_name = "localhost";
	int port = 8080;
	std::unique_ptr<Router> router;
};