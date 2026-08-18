cmake_minimum_required(VERSION 3.20)

project(JohtoEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(JOHTOENGINE_USE_FETCHCONTENT "Fetch SDL2, glad and glm during configure" ON)

set(SDL2_TARGET SDL2::SDL2)
set(GLAD_TARGET glad::glad)
set(GLM_TARGET glm::glm)

if(JOHTOENGINE_USE_FETCHCONTENT)
    include(FetchContent)

    set(SDL_TEST OFF CACHE BOOL "" FORCE)
    set(SDL_SHARED ON CACHE BOOL "" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        SDL2
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-2.30.6
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(SDL2)

    FetchContent_Declare(
        glad
        GIT_REPOSITORY https://github.com/Dav1dde/glad.git
        GIT_TAG v0.1.36
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glad)

    FetchContent_Declare(
        glm
        GIT_REPOSITORY https://github.com/g-truc/glm.git
        GIT_TAG 1.0.1
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(glm)

    if(TARGET glad AND NOT TARGET glad::glad)
        set(GLAD_TARGET glad)
    endif()
endif()

if(NOT JOHTOENGINE_USE_FETCHCONTENT)
    find_package(SDL2 CONFIG REQUIRED)
    find_package(glad CONFIG REQUIRED)
    find_package(glm CONFIG REQUIRED)
endif()

add_subdirectory(Engine)
add_subdirectory(Sandbox)
