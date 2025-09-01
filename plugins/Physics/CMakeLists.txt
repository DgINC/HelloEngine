
cmake_minimum_required(VERSION 3.20)
project(Physics LANGUAGES CXX)

add_library(Physics SHARED Physics.cpp)
target_include_directories(Physics PRIVATE ${CMAKE_SOURCE_DIR}/include)
set_target_properties(Physics PROPERTIES PREFIX "")
