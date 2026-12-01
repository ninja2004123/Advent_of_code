cmake_minimum_required(VERSION 3.23)

project(AdventOfCode2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_compile_options(-Wall -Wextra -Wpedantic)

find_package(CppUTest REQUIRED)
enable_testing()

# Every Day_* folder is picked up automatically.
file(GLOB days CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/Day_*)
# The template has no input file, so it is not built.
list(FILTER days EXCLUDE REGEX "_template$")
foreach(day IN LISTS days)
	add_subdirectory(${day})
endforeach()
