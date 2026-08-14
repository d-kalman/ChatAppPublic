#pragma once

#define RESTINIO_USE_BOOST_ASIO
#include <restinio\core.hpp>

using router_t = restinio::router::express_router_t<>;
using handler_t = std::function<restinio::request_handling_status_t(restinio::request_handle_t, restinio::router::route_params_t)>;

using traits_t =
restinio::traits_t<
	restinio::asio_timer_manager_t,
	restinio::single_threaded_ostream_logger_t,
	router_t >;



template < typename RESP >
RESP init_resp(RESP resp)
{
    resp.append_header("Server", "ChatApplication");
    resp.append_header_date_field()
        .append_header("Content-Type", "text/plain; charset=utf-8");

    return resp;
}