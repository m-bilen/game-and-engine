cmake_minimum_required(VERSION 3.20)
project(game_and_engine LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

set(SDL_SHARED OFF CACHE BOOl "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)

FetchContent_Declare(
	SDL3
	GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
	GIT_TAG release-3.4.12
	GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(SDL3)

add_library(glad STATIC external/glad/src/glad.c)
target_include_directories(glad PUBLIC external/glad/include)
add_executable(game
    src/main.cpp
    src/engine/Vec2.cpp
    src/engine/Sdl.cpp
    src/engine/Window.cpp
	src/engine/Shader.cpp
	src/engine/Mesh.cpp
	src/engine/File.cpp
 "src/engine/color.h")
 target_compile_definitions(game PRIVATE SHADER_KLASORU="${CMAKE_SOURCE_DIR}/shaders")
target_include_directories(game PRIVATE src)
target_link_libraries(game PRIVATE SDL3::SDL3-static glad)