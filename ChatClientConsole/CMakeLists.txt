add_executable (ChatClient 
    "src/ChatClient.cpp"
    "include/ChatClient.h"
    "include/UserSession.h"
    "src/UserSession.cpp"
    "include/Commands.h"
    "src/Commands.cpp"
    "include/MessageClient.h"
    "src/MessageClient.cpp"
    "include/GUI.h"
    "src/GUI.cpp"
    "include/GUIImplementation.h"
    "src/GUIImplementation.cpp"
    "include/ICommand.h"
    "src/Actions.cpp" 
    "include/client_util.h"
    "src/client_util.cpp" )

target_include_directories(ChatClient PUBLIC "./include")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ChatClient PROPERTY CXX_STANDARD 20)
endif()

find_package(cpr REQUIRED)
target_link_libraries(ChatClient PUBLIC cpr::cpr)

#find_package(openssl REQUIRED)
#target_link_libraries(ChatClient PUBLIC OpenSSL::Crypto)

find_package(unofficial-pdcurses CONFIG REQUIRED)
target_link_libraries(ChatClient PUBLIC unofficial::pdcurses::pdcurses)

find_package(ixwebsocket CONFIG REQUIRED)
# bcrypt: mbedtls (static, pulled in by ixwebsocket) uses BCryptGenRandom
# but the vcpkg port does not propagate the system library.
target_link_libraries(ChatClient PRIVATE ixwebsocket::ixwebsocket bcrypt)

#find_package(jsoncpp CONFIG REQUIRED)
#target_link_libraries(ChatClient PUBLIC JsonCpp::JsonCpp)

target_link_libraries(ChatClient PUBLIC Communication)
target_link_libraries(ChatClient PUBLIC ChatAppData)