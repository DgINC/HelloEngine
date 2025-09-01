
cmake_minimum_required(VERSION 3.20)
project(AI LANGUAGES CXX)

add_library(AI SHARED AI.cpp)
target_include_directories(AI PRIVATE ${CMAKE_SOURCE_DIR}/include)
set_target_properties(AI PROPERTIES PREFIX "")
