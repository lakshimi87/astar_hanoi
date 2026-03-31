cmake_minimum_required(VERSION 3.10)
project(HanoiCLI)

set(CMAKE_CXX_STANDARD 11)

add_executable(hanoi_cli
    main.cpp
    SolveHanoi.cpp
)

target_include_directories(hanoi_cli PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
