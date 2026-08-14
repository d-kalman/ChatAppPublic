#pragma once

#include <memory>
#include <string>
#include <vector>

#include "restinio_util.h"

#include "Handler.h"
#include "IHandlerManager.h"

using router_t = restinio::router::express_router_t<>;
using handler_t = std::function<restinio::request_handling_status_t(restinio::request_handle_t, restinio::router::route_params_t)>;

class ChatServerHandlerManager : IHandlerManager {
public:
	void configure() override;
	std::vector<Handler> get_handler_list_for_get();
	std::vector<Handler> get_handler_list_for_post();
	std::vector<Handler> get_handler_list_for_put();
	std::vector<Handler> get_handler_list_for_delete();


private:
	std::vector<Handler> handler_list_for_get;
	std::vector<Handler> handler_list_for_post;
	std::vector<Handler> handler_list_for_put;
	std::vector<Handler> handler_list_for_delete;
};