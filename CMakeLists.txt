cmake_minimum_required(VERSION 4.3.1)
project(holowil)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/../dist")

add_executable(holowil
	src/main.cpp
	src/cmd.cpp
	src/bin.cpp
)

add_library(argparse INTERFACE)
target_include_directories(argparse INTERFACE include/argparse)

add_library(json INTERFACE)
target_include_directories(json INTERFACE include/json)

add_library(acheron INTERFACE)
target_include_directories(acheron INTERFACE include/acheron)

set(CPR_CURL_USE_LIBPSL OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory("${CMAKE_SOURCE_DIR}/include/cpr-1.15.1")

target_link_libraries(holowil PRIVATE argparse json acheron cpr)
