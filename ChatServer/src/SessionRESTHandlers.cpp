#include "SessionRESTHandlers.h"

#include <json/json.h>

#include "DataAccess.h"
#include "UserData.h"
#include "Session.h"

//Creates an authenticated session for logging in a specific user
restinio::request_handling_status_t RESTHandlers::SessionHandlers::post_session_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {
    std::string body = req->body();
    UserData input_user_data = UserData::parse(body);
    UserData user = DataAccess::get_user_data(input_user_data.user_id);

    if (user.user_id.empty()) {
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::not_found, std::string("user doesn't exist"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("")
            .done();
    }
    else if (input_user_data.hash_password != user.hash_password) {
        auto status_line = restinio::http_status_line_t(restinio::status_code::unauthorized, std::string("incorrect password"));
        auto resp = init_resp(req->create_response(std::move(status_line))); //Move not mandatory, handled down the line.

        resp.append_header(restinio::http_field::content_type, "text/plain; charset=utf-8");
        resp.set_body("");
        resp.done();
    }
    else {
        std::string session_id = DataAccess::write_session_data(user.user_id);
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::ok, std::string("successful login"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body(user.user_id + "|" + session_id)
            .done();
    }

    return restinio::request_accepted();
}
//Deletes an authenticated session for logging out a specific user
restinio::request_handling_status_t RESTHandlers::SessionHandlers::delete_session_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {

    //auto session_id_option = param.get_param(restinio::string_view_t("session_id"));
    const auto params = restinio::parse_query(req->header().query());
    auto session_id_option = params.get_param(restinio::string_view_t("session_id"));
    std::string_view session_id;
    if (session_id_option.has_value()) {
        session_id = session_id_option.value();
        std::cout << session_id << "\n";
        DataAccess::delete_session_data(std::string(session_id));
        return restinio::request_accepted();
    }
    else {
        return restinio::request_rejected();
    }

}
//Changes a certain session to be linked to a specific chatroom
restinio::request_handling_status_t RESTHandlers::SessionHandlers::put_session_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {
    std::string body = req->body();
    ChatRoomData chatroom_data = ChatRoomData::parse(body);
    Session session = DataAccess::get_session_data(chatroom_data.session_id); //TODO Check the correctness of session data
    ChatRoom chatroom = DataAccess::get_chatroom_data(chatroom_data.chatroom.chatroom_id);

    if (chatroom.chatroom_id.empty()) {

        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::not_found, std::string("chatroom doesn't exist"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("Can't join, doesn't exist")
            .done();
    }
    else {
        session.current_chat_room_id = chatroom.chatroom_id;
        DataAccess::update_session_chatroom_id(session.session_id, session.current_chat_room_id);
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::ok, std::string("chatroom exists, joined"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("Chatroom joined")
            .done();
    }
    return restinio::request_accepted();
}