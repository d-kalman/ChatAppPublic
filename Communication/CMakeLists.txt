add_library (Communication
                "include/restinio_util.h" 
                "include/util.h" 
                "src/util.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET Communication PROPERTY CXX_STANDARD 20)
endif()

#SET(CMAKE_INCLUDE_PATH ${CMAKE_INCLUDE_PATH} "C:/local/boost_1_89_0")
#SET(CMAKE_LIBRARY_PATH ${CMAKE_LIBRARY_PATH} "C:/local/boost_1_89_0/lib")
#SET(CMAKE_PREFIX_PATH ${CMAKE_PREFIX_PATH} "C:/local/boost_1_89_0/lib64-msvc-14.3/cmake/Boost-1.89.0")

set(Boost_ADDITIONAL_VERSIONS "1.89")
set(Boost_DIR "C:/local/boost_1_89_0/lib64-msvc-14.3/cmake/Boost-1.89.0")
find_package(Boost CONFIG REQUIRED)

IF (Boost_FOUND)
    INCLUDE_DIRECTORIES(${Boost_INCLUDE_DIRS})
    ADD_DEFINITIONS( "-DHAS_BOOST" )
ENDIF()

find_package(restinio CONFIG REQUIRED)

#set_target_properties(restinio::restinio PROPERTIES
#  INTERFACE_COMPILE_DEFINITIONS "RESTINIO_USE_BOOST_ASIO")

target_link_libraries(Communication PUBLIC ${Boost_INCLUDE_DIRS})
target_link_libraries(Communication PUBLIC restinio::restinio)

find_package(libpqxx CONFIG REQUIRED)
target_link_libraries(Communication PRIVATE libpqxx::pqxx)

find_package(jsoncpp CONFIG REQUIRED)
target_link_libraries(Communication PUBLIC JsonCpp::JsonCpp)

find_package(openssl REQUIRED)
target_link_libraries(Communication PUBLIC OpenSSL::Crypto)

target_link_libraries(Communication PUBLIC ChatAppData)

target_include_directories(Communication PUBLIC "./include")