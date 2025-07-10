cmake_minimum_required(VERSION 3.24)
include(FetchContent)
set(FETCHCONTENT_QUIET OFF)

project(LightScreenpen VERSION 0.0.1)
set(HEADER_DIR "${PROJECT_SOURCE_DIR}/include")

set(SDL_STATIC ON)
set(SDL_SHARED OFF)
FetchContent_Declare(SDL3
    GIT_REPOSITORY       https://github.com/libsdl-org/SDL.git
    GIT_TAG              release-3.2.14
    GIT_SHALLOW          ON
    GIT_PROGRESS         ON
    EXCLUDE_FROM_ALL
)
FetchContent_MakeAvailable(SDL3)

add_executable(light-screenpen
    src/canvas.cpp
    src/error.cpp
    src/main.cpp
    src/render_geometry.cpp
    src/window.cpp
)
target_compile_features(light-screenpen PRIVATE cxx_std_20)
target_link_libraries(light-screenpen PRIVATE SDL3::SDL3)
target_include_directories(light-screenpen PRIVATE "${HEADER_DIR}")
