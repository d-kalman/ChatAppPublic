#pragma once
#include <string>

#include <ixwebsocket\IXWebSocket.h>

class MessageClient {

public:
	MessageClient(std::string url, int port) : url(url), port(port) {}
	void configure();
	void run();
	void send_message();
	void set_incoming_message_handler();
private:
	std::string url;
	int port;
	ix::WebSocket message_socket;


};