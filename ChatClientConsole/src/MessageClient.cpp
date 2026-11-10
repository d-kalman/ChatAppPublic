#include <iostream>

#include "MessageClient.h"

void MessageClient::configure() 
{
	std::string endpoint = url + ":" + std::to_string(port);
	message_socket.setUrl(endpoint);
    message_socket.setPingInterval(45);
    message_socket.enablePerMessageDeflate();
}

void MessageClient::send_message()
{

}

void MessageClient::set_incoming_message_handler()
{
    message_socket.setOnMessageCallback([](const ix::WebSocketMessagePtr& msg)
    {
        if (msg->type == ix::WebSocketMessageType::Message)
        {
            std::cout << msg->str << std::endl;
        }
    });

}

void MessageClient::run() {
    message_socket.start();
}
