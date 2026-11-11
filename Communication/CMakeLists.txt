add_library (Communication
                "include/restinio_util.h" 
                "include/util.h" 
                "src/util.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Communication PROPERTY CXX_STANDARD 20)
endif()

find_package(restinio CONFIG REQUIRED)

target_link_libraries(Communication PUBLIC restinio::restinio)

find_package(libpqxx CONFIG REQUIRED)
target_link_libraries(Communication PRIVATE libpqxx::pqxx)

find_package(jsoncpp CONFIG REQUIRED)
target_link_libraries(Communication PUBLIC JsonCpp::JsonCpp)

find_package(openssl REQUIRED)
target_link_libraries(Communication PUBLIC OpenSSL::Crypto)

target_link_libraries(Communication PUBLIC ChatAppData)

target_include_directories(Communication PUBLIC "./include")