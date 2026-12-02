cmake_minimum_required(VERSION 3.26)
project(AOC26 CXX)

# Set the C standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_C_FLAGS_DEBUG "${CMAKE_C_FLAGS_DEBUG} -g")
endif()

file(GLOB_RECURSE CORE_SOURCES CONFIGURE_DEPENDS "src/day_1/*.cpp")
add_library(aoc_core STATIC ${CORE_SOURCES})
target_include_directories(aoc_core PUBLIC src)

# Tools emulator library 
file(GLOB_RECURSE TOOL_SOURCES CONFIGURE_DEPENDS "src/tools/*.cpp")
add_library(aoc_tools STATIC ${TOOL_SOURCES})
target_include_directories(aoc_tools PUBLIC src)

target_link_libraries(aoc_core PUBLIC aoc_tools)

add_executable(AOC26 src/day_1/main.cpp)
target_link_libraries(AOC26 PRIVATE aoc_core aoc_tools)