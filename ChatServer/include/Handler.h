#pragma once


#include "restinio_util.h"

#include <memory>
#include <string>

using router_t = restinio::router::express_router_t<>;

struct Handler {
	restinio::string_view_t url;
	std::function<restinio::request_handling_status_t(restinio::request_handle_t, restinio::router::route_params_t)> handler;

	Handler(restinio::string_view_t url, std::function<restinio::request_handling_status_t(restinio::request_handle_t, restinio::router::route_params_t)> handler)
		: url(url), handler(handler)
	{
	}
};