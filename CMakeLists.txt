cmake_minimum_required(VERSION 3.24)

project(
    itmoloops
    VERSION 1.0
    DESCRIPTION "C++ Year 2025 labwork5"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)

# Для дебага/без дебага
if(ENABLE_DEBUG)
    add_definitions(-DDEBUG)
    message(STATUS "DEBUG macro is defined")
else()
    message(STATUS "DEBUG macro is NOT defined")
endif()

# дебаг - хотим больше инфы, релиз - главное быстро
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g -O0 -Wall")
    message(STATUS "Debug build flags: ${CMAKE_CXX_FLAGS_DEBUG}")
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_CXX_FLAGS_RELEASE "${CMAKE_CXX_FLAGS_RELEASE} -O3")
    message(STATUS "Release build flags: ${CMAKE_CXX_FLAGS_RELEASE}")
endif()
#

add_subdirectory(lib)
add_subdirectory(bin)

enable_testing()
add_subdirectory(tests)