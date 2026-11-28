cmake_minimum_required(VERSION 3.20)
project(AIMAN CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenSSL REQUIRED)

add_executable(AIMAN AIMAN.cpp)
target_link_libraries(AIMAN PRIVATE OpenSSL::Crypto)
