cmake_minimum_required(VERSION 3.20)
project(AI LANGUAGES CXX)

include(${CMAKE_SOURCE_DIR}/cmake/HelloPlugin.cmake)

hello_plugin(${PROJECT_NAME} AI.cpp Tests.cpp)
