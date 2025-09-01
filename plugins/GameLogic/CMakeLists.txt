
cmake_minimum_required(VERSION 3.20)
project(GameLogic LANGUAGES CXX)

add_library(GameLogic SHARED GameLogic.cpp)
target_include_directories(GameLogic PRIVATE ${CMAKE_SOURCE_DIR}/include)
set_target_properties(GameLogic PROPERTIES PREFIX "")
