
cmake_minimum_required(VERSION 3.16)
project(lab3_keydist CXX)

find_package(OpenSSL REQUIRED)
add_executable(lab3_keydist main.cpp)
target_link_libraries(lab3_keydist PRIVATE OpenSSL::Crypto)
