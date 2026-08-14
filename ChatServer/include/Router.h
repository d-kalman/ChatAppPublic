#pragma once

#include "restinio_util.h"

class Router {
public:
    //TODO rename it to create router
    std::unique_ptr<router_t> configure();
};