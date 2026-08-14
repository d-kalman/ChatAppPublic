#include "Server.h"
#include <fstream>
#include "util.h"
#include "DataAccess.h"

void Server::run() {
	std::cout << "Running the server\n";

    restinio::run(
        restinio::on_this_thread<traits_t>()
        .port(port)
        .address(host_name)
        .request_handler(router->configure()));
}

void Server::configure() {
    std::fstream fs{ "../../server.cfg", fs.in };
    if (!fs.is_open()) {
        std::cout << "failed to open the config file\n";
        std::cout << "Using default values\n";
    } else {
        std::unordered_map<std::string, std::string> configs;
        for (std::string line; std::getline(fs, line);) {
            auto key_value_pair = util::parse_input(line, ':');
            configs[key_value_pair[0]] = key_value_pair[1];
        }
        port = std::stoi(configs["port"]);
        host_name = configs["host_name"];
        DataAccess::set_connection_string(configs["connection_string"]);
    }
    return;
}