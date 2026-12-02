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

file(GLOB AOC_INPUT CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/input/*"
)

file(GLOB_RECURSE TOOL_SOURCES CONFIGURE_DEPENDS "src/tools/*.cpp")
add_library(aoc_tools STATIC ${TOOL_SOURCES})
target_include_directories(aoc_tools PUBLIC src)

file(GLOB_RECURSE MAIN_SOURCES "src/main/*.cpp")

foreach(MAIN_SOURCE ${MAIN_SOURCES})
    get_filename_component(MAIN_NAME ${MAIN_SOURCE} NAME_WE)

    add_executable(${MAIN_NAME} ${MAIN_SOURCE})
    target_link_libraries(${MAIN_NAME} PRIVATE aoc_tools)
endforeach()

if(AOC_INPUT)
    add_custom_target(copy_input_data ALL
        COMMAND ${CMAKE_COMMAND} -E make_directory "${CMAKE_CURRENT_BINARY_DIR}/input"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different ${AOC_INPUT} "${CMAKE_CURRENT_BINARY_DIR}/input"
    )
endif()