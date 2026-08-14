add_library (ChatAppData
	"include/UserData.h"
    "include/Message.h" 
    "src/Message.cpp" 
    "include/Session.h" 
    "include/ChatRoom.h" 
    "src/ChatRoom.cpp" 
    "src/Session.cpp" 
    "src/UserData.cpp"
)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET ChatAppData PROPERTY CXX_STANDARD 20)
endif()

target_include_directories(ChatAppData PUBLIC "./include")

target_link_libraries(ChatAppData PUBLIC Communication)