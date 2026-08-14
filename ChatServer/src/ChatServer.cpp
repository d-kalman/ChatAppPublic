// MyChatApplication.cpp : Defines the entry point for the application.
//

#include "ChatServer.h"

using namespace std;

int main()
{
	Server server;
	server.configure();
	server.run();
	return 0;
}
