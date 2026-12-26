cmake_minimum_required(VERSION 3.16)
project(mylang CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug)
endif()

add_executable(mylang
  src/main.cpp
  src/scanner.cpp
)

target_compile_options(mylang PRIVATE -Wall -Wextra -Wpedantic)
