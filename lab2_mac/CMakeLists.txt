cmake_minimum_required(VERSION 3.16)
project(mac_tool CXX)

find_package(OpenSSL REQUIRED)

add_executable(mac_tool main.cpp)

target_link_libraries(mac_tool PRIVATE OpenSSL::Crypto)

