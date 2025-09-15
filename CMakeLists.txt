cmake_minimum_required(VERSION 4.0)
project(ddpcpp)

set(CMAKE_CXX_STANDARD 23)

find_package(Boost REQUIRED)

add_subdirectory(src)