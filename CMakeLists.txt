cmake_minimum_required(VERSION 3.16)
project(hermes C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(hermes
    src/main.c
)

target_include_directories(hermes PRIVATE include)
