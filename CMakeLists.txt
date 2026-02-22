cmake_minimum_required(VERSION 3.20)
project(bloom_filter LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(bloom_filter INTERFACE)
add_library(bloom_filter::bloom_filter ALIAS bloom_filter)

target_include_directories(bloom_filter INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(bloom_filter INTERFACE /W4 /permissive-)
else()
  target_compile_options(bloom_filter INTERFACE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
enable_testing()

add_executable(bloom_filter_basic_test tests/test_basic.cpp)
target_link_libraries(bloom_filter_basic_test PRIVATE bloom_filter::bloom_filter)
add_test(NAME bloom_filter.basic COMMAND bloom_filter_basic_test)
