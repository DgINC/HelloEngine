cmake_minimum_required(VERSION 3.20)
project(HelloEngine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CMakePrintHelpers)

# Глобальный флаг: включить все stubs
option(HELLOENGINE_PROFILE_PLUGINS "Build all plugin stubs for profiling" OFF)

# include dir
include_directories(${CMAKE_SOURCE_DIR}/include)

# build engine core
add_subdirectory(src)

file(GLOB PLUGINS_DIR_LIST LIST_DIRECTORIES true "${CMAKE_SOURCE_DIR}/plugins/*")
foreach(item ${PLUGINS_DIR_LIST})
	if(IS_DIRECTORY ${item})
		add_subdirectory(${item})
	endif()
endforeach()
