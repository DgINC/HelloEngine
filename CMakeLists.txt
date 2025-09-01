cmake_minimum_required(VERSION 3.20)
project(HelloEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# include dir
include_directories(${CMAKE_SOURCE_DIR}/include)

# build engine core
add_subdirectory(src)

# build plugins
add_subdirectory(plugins/GameLogic)
add_subdirectory(plugins/Physics)
add_subdirectory(plugins/AI)
