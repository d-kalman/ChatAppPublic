# CMakeList.txt : CMake project for ChatServer, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (ChatServer "./src/ChatServer.cpp" 
                           "./include/ChatServer.h"
                           "./src/ChatServerHandlerManager.cpp"
                           "./include/ChatServerHandlerManager.h"
                           "src/DataAccess.cpp"
                           "include/DataAccess.h"
                           "include/IDatabaseAccessor.h"
                           "./src/PlainTextReader.cpp"
                           "./include/PlainTextReader.h"
                           "./src/PostgreSQLConnector.cpp"
                           "./include/PostgreSQLConnector.h"
                           "./src/Router.cpp"
                           "./include/Router.h"
                           "./src/Server.cpp"
                           "./include/Server.h"
                            "include/SessionRESTHandlers.h" 
                            "src/SessionRESTHandlers.cpp"
                            "include/SimpleCache.h" 
                            "src/SimpleCache.cpp" "include/MessageServer.h" "src/MessageServer.cpp")
target_include_directories(ChatServer PUBLIC "./include")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ChatServer PROPERTY CXX_STANDARD 20)
endif()

set(Boost_ADDITIONAL_VERSIONS "1.89")
set(Boost_DIR "C:/local/boost_1_89_0/lib64-msvc-14.3/cmake/Boost-1.89.0")
FIND_PACKAGE(Boost)
IF (Boost_FOUND)
    INCLUDE_DIRECTORIES(${Boost_INCLUDE_DIRS})
    INCLUDE_DIRECTORIES(${Boost_INCLUDE_DIRS}/boost)
    ADD_DEFINITIONS( "-DHAS_BOOST" )
ENDIF()

find_package(ixwebsocket CONFIG REQUIRED)
target_link_libraries(ChatServer PRIVATE ixwebsocket::ixwebsocket)

target_link_libraries(ChatServer PUBLIC ChatAppData)
target_link_libraries(ChatServer PUBLIC Communication)

# TODO: Add tests and install targets if needed.
