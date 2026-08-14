#include "Router.h"

#include <memory>
#include <string>
#include <vector>

#include "Handler.h"
#include "ChatServerHandlerManager.h"


std::unique_ptr<router_t> Router::configure() {
    auto router = std::make_unique<router_t>();
    ChatServerHandlerManager handle_manager;
    handle_manager.configure();
    auto handler_list = handle_manager.get_handler_list_for_get();
    for (auto& handler : handler_list) {
        router->http_get(handler.url, handler.handler);
    }
    handler_list = handle_manager.get_handler_list_for_post();
    for (auto& handler : handler_list) {
        router->http_post(handler.url, handler.handler);
    }
    handler_list = handle_manager.get_handler_list_for_put();
    for (auto& handler : handler_list) {
        router->http_put(handler.url, handler.handler);
    }
    handler_list = handle_manager.get_handler_list_for_delete();
    for (auto& handler : handler_list) {
        router->http_delete(handler.url, handler.handler);
    }
    return router;
}