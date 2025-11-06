cmake_minimum_required(VERSION 4.0)
project(Project4)

set(CMAKE_CXX_STANDARD 20)

add_executable(Project4 main.cpp
        Decoder.cpp
        Decoder.hpp
        utils.hpp
        utils.cpp)
