cmake_minimum_required(VERSION 3.24)

project(
  snakepp
  VERSION 0.1.0
  DESCRIPTION "Snake++ - polished retro snake in C++20 and SDL3"
  LANGUAGES CXX
)

include(CTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

function(snakepp_enable_warnings target_name)
  if(MSVC)
    target_compile_options(
      ${target_name}
      PRIVATE
        /W4
        /permissive-
        /EHsc
        /Zc:__cplusplus
    )
  else()
    target_compile_options(
      ${target_name}
      PRIVATE
        -Wall
        -Wextra
        -Wpedantic
        -Wshadow
        -Wconversion
    )
  endif()
endfunction()

add_library(
  snakepp_core
  STATIC
    src/GameConfig.cpp
    src/GameState.cpp
    src/ConfigStore.cpp
)

target_include_directories(
  snakepp_core
  PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(snakepp_core PUBLIC cxx_std_20)
snakepp_enable_warnings(snakepp_core)

find_package(SDL3 CONFIG QUIET)

if(NOT SDL3_FOUND)
  include(FetchContent)

  set(SDL_SHARED ON CACHE BOOL "Build SDL shared library" FORCE)
  set(SDL_STATIC OFF CACHE BOOL "Skip SDL static library" FORCE)
  set(SDL_TEST_LIBRARY OFF CACHE BOOL "Skip SDL test library" FORCE)

  message(STATUS "SDL3 not found locally. Fetching official SDL3 sources with FetchContent...")

  FetchContent_Declare(
    SDL3
    GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
    GIT_TAG release-3.2.0
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(SDL3)
endif()

set(SNAKEPP_SDL_TARGET "")
foreach(candidate SDL3::SDL3 SDL3::SDL3-shared SDL3::SDL3-static)
  if(TARGET ${candidate})
    set(SNAKEPP_SDL_TARGET ${candidate})
    break()
  endif()
endforeach()

if(SNAKEPP_SDL_TARGET STREQUAL "")
  message(FATAL_ERROR "No usable SDL3 target was exported by find_package(SDL3).")
endif()

add_executable(
  snakepp
  src/main.cpp
  src/App.cpp
  src/Renderer2D.cpp
  src/AudioSynth.cpp
  src/Screens.cpp
)

target_link_libraries(
  snakepp
  PRIVATE
    snakepp_core
    ${SNAKEPP_SDL_TARGET}
)

if(TARGET SDL3::SDL3main)
  target_link_libraries(snakepp PRIVATE SDL3::SDL3main)
endif()

target_compile_features(snakepp PRIVATE cxx_std_20)
snakepp_enable_warnings(snakepp)

if(WIN32)
  add_custom_command(
    TARGET snakepp
    POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_RUNTIME_DLLS:snakepp>
            $<TARGET_FILE_DIR:snakepp>
    COMMAND_EXPAND_LISTS
  )
endif()

if(BUILD_TESTING)
  add_executable(
    snakepp_core_tests
    tests/CoreTests.cpp
  )

  target_link_libraries(snakepp_core_tests PRIVATE snakepp_core)
  target_compile_features(snakepp_core_tests PRIVATE cxx_std_20)
  snakepp_enable_warnings(snakepp_core_tests)

  add_test(NAME snakepp-core-tests COMMAND snakepp_core_tests)
endif()
