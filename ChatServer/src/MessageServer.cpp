#include "MessageServer.h"

void MessageServer::configure()
{
	set_on_message_callback();
    auto res = message_server.listen();
    if (!res.first)
    {
        return;
    }
}

void MessageServer::set_on_message_callback()
{
	message_server.setOnClientMessageCallback(
        [](std::shared_ptr<ix::ConnectionState> connection_state,
            ix::WebSocket& web_socket,
            const ix::WebSocketMessagePtr& msg) {

        std::cout << "Remote ip: " << connection_state->getRemoteIp() << std::endl;

        if (msg->type == ix::WebSocketMessageType::Open)
        {
            std::cout << "New connection" << std::endl;

            std::cout << "id: " << connection_state->getId() << std::endl;

            std::cout << "Uri: " << msg->openInfo.uri << std::endl;

            std::cout << "Headers:" << std::endl;
            for (auto& it : msg->openInfo.headers)
            {
                std::cout << "\t" << it.first << ": " << it.second << std::endl;
            }
        }
        else if (msg->type == ix::WebSocketMessageType::Message)
        {
            std::cout << "Received: " << msg->str << std::endl;
            web_socket.send(msg->str, msg->binary);
        }
    });
}
void MessageServer::run() {
    message_server.start();
}

void MessageServer::stop() {
    message_server.stop();
}