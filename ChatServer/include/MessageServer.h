#pragma once

#include <iostream>
#include <ixwebsocket\IXWebSocketServer.h>

class MessageServer 
{
public:
	void configure();
	void run();
	void stop();
	MessageServer(std::string url, int port) : url(url), port(port), message_server(ix::WebSocketServer(port, url)) {
		ix::initNetSystem();
	};
	~MessageServer() {
		ix::uninitNetSystem();
	}
private:
	std::string url;
	int port;
	ix::WebSocketServer message_server;
	void set_on_message_callback();
};