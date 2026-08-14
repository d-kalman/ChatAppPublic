#pragma once

#include "restinio_util.h"

namespace RESTHandlers{
	namespace SessionHandlers {
		restinio::request_handling_status_t post_session_handler(restinio::request_handle_t req, restinio::router::route_params_t param);
		restinio::request_handling_status_t delete_session_handler(restinio::request_handle_t req, restinio::router::route_params_t param);
		restinio::request_handling_status_t put_session_handler(restinio::request_handle_t req, restinio::router::route_params_t param);
	}
}