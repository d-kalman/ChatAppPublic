#include "Actions.h"
#include <cpr/cpr.h>

bool Actions::request_session_delete(std::string session_id) {
	bool result = false;
	cpr::Response r = cpr::Delete(
		cpr::Url{ "localhost:8080/session?session_id=" + session_id},
		cpr::Body{},
		cpr::Header{ {"Content-Type", "text/plain"} });
	if (r.status_code == 200) {
		result = true;
	}
	else {
		result = false;
	}
	return result;
}