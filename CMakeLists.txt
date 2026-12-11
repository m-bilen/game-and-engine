cmake_minimum_required(VERSION 3.20)
project(game_and_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(game src/main.cpp)
