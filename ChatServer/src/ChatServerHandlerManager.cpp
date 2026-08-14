#include "ChatServerHandlerManager.h"
#include <json/json.h>

#include "DataAccess.h"
#include "UserData.h"
#include "ChatRoom.h"
#include "Message.h"

#include "SessionRESTHandlers.h"

//Standalone definition of handlers

//Gives back user information
restinio::request_handling_status_t get_user_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {
    std::string body = req->body();
    UserData input_user_data = UserData::parse(body);
    auto user = DataAccess::get_user_data(input_user_data.user_id);

    if (user.user_id.empty()) {
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::not_found, std::string("user doesn't exist"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("")
            .done();
    }
    else { 
        //TODO user data retrieve
    }
    return restinio::request_not_handled();
}

//Creates a new user
restinio::request_handling_status_t post_user_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {
    std::cout << "create user called\n";
    std::string body = req->body();
    UserData user_data = UserData::parse(body);
    UserData user = DataAccess::get_user_data(user_data.user_id);
    //New user created
    if (user.user_id.empty()) {
        //reader->write("user_table", body);
        DataAccess::write_user_data(user_data);
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::ok, std::string("user created"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("User " + user_data.user_id + " created")
            .done();
    }
    //User exists
    else {
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::found, std::string("user exists"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("User " + user.user_id + " already exists, try to login")
            .done();
    }
    return restinio::request_accepted();
}

//Handles a message sent in a session, by the authenticated user into the current chatroom
restinio::request_handling_status_t post_message_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {
    std::cout << "message handler called\n";
    std::string body = req->body();
    Message m = Message::parse_body(body); //TODO: timestamping is incorrect, should be done by the DataAccess
    Session session = DataAccess::get_session_data(m.get_session_id());
    m.set_chatroom_id(session.current_chat_room_id);
    //TODO:prototyped using the same handler for asking latest messages.
    DataAccess::write_message(m);
    init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::ok, "")))
        .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
        .set_body(m.message_to_string())
        .done();
    return restinio::request_accepted();
}

//Get messages from a chatroom
restinio::request_handling_status_t get_message_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {
    std::cout << "message handler called\n";
    std::string body = req->body();
    Message input_message = Message::parse_body(body); //TODO: timestamping is incorrect, should be done by the DataAccess
    Session session = DataAccess::get_session_data(input_message.get_session_id());
    input_message.set_chatroom_id(session.current_chat_room_id);
    //TODO:prototyped using the same handler for asking latest messages.
    if (input_message.time_stamp) {
        std::vector<Message> latest_messages = DataAccess::get_latest_messages(session.current_chat_room_id, input_message.time_stamp);
        Json::Value messages_root;
        for (auto& msg : latest_messages) {
            Json::Value message_json;
            //message["chatroom_id"] = m.chatroom_id;
            message_json["content"] = msg.content;
            message_json["user_id"] = msg.user_id;
            message_json["time_stamp"] = msg.time_stamp;
            messages_root.append(message_json);
        }
        Json::StreamWriterBuilder builder;
        const std::string json_file = Json::writeString(builder, messages_root);
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::ok, "")))
            .append_header(restinio::http_field::content_type, "text/json; charset=utf-8")
            .set_body(json_file)
            .done();
    }
    return restinio::request_accepted();
}

//Creates a new chatroom
restinio::request_handling_status_t post_chatroom_handler(restinio::request_handle_t req, restinio::router::route_params_t param) {
    std::cout << "create chatroom called\n";
    std::string body = req->body();
    ChatRoomData chatroom_data = ChatRoomData::parse(body);
    Session session = DataAccess::get_session_data(chatroom_data.session_id); //TODO Check the correctness of session data
    ChatRoom chatroom = DataAccess::get_chatroom_data(chatroom_data.chatroom.chatroom_id);

    //New user created
    if (chatroom.chatroom_id.empty()) {
        DataAccess::write_chatroom_data(chatroom_data.chatroom.chatroom_id, session.user_id);
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::ok, std::string("chatroom created"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("created")
            .done();
    }
    //User exists
    else {
        init_resp(req->create_response(restinio::http_status_line_t(restinio::status_code::found, std::string("chatroom exists"))))
            .append_header(restinio::http_field::content_type, "text/plain; charset=utf-8")
            .set_body("Chatroom already exists, try to join")
            .done();
    }
    return restinio::request_accepted();
}

std::vector<Handler> ChatServerHandlerManager::get_handler_list_for_get() {
    return handler_list_for_get;
}
std::vector<Handler> ChatServerHandlerManager::get_handler_list_for_post() {
    return handler_list_for_post;
}
std::vector<Handler> ChatServerHandlerManager::get_handler_list_for_put() {
    return handler_list_for_put;
}
std::vector<Handler> ChatServerHandlerManager::get_handler_list_for_delete() {
    return handler_list_for_delete;
}
void ChatServerHandlerManager::configure() {
    //User resource
    handler_t handler = std::bind(get_user_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_get.emplace_back("/user", handler);
    handler = std::bind(post_user_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_post.emplace_back("/user", handler);

    //Message resource
    handler = std::bind(post_message_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_post.emplace_back("/message", handler);
    handler = std::bind(get_message_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_get.emplace_back("/message", handler);

    //Chatroom resource
    handler = std::bind(post_chatroom_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_post.emplace_back("/chatroom", handler);

    //Session resources - login, logout
    handler = std::bind(RESTHandlers::SessionHandlers::post_session_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_post.emplace_back("/session", handler);
    /*handler = std::bind(get_session_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_get.emplace_back("/session", handler);*/
    handler = std::bind(RESTHandlers::SessionHandlers::put_session_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_put.emplace_back("/session", handler);
    handler = std::bind(RESTHandlers::SessionHandlers::delete_session_handler, std::placeholders::_1, std::placeholders::_2);
    handler_list_for_delete.emplace_back("/session", handler);
}