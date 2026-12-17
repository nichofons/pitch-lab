cmake_minimum_required(VERSION 3.25)
project(pitchlab LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(PITCHLAB_SANITIZE "Build with AddressSanitizer and UndefinedBehaviorSanitizer (GCC/Clang)" OFF)
option(PITCHLAB_WERROR "Treat compiler warnings as errors" ON)

# Warnings for our own targets only.
add_library(pitchlab_warnings INTERFACE)
if(MSVC)
  target_compile_options(pitchlab_warnings INTERFACE /W4 /permissive- /utf-8)
  if(PITCHLAB_WERROR)
    target_compile_options(pitchlab_warnings INTERFACE /WX)
  endif()
else()
  target_compile_options(pitchlab_warnings INTERFACE
    -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion -Wold-style-cast)
  if(PITCHLAB_WERROR)
    target_compile_options(pitchlab_warnings INTERFACE -Werror)
  endif()
endif()

if(PITCHLAB_SANITIZE AND NOT MSVC)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -fno-sanitize-recover=all)
  add_link_options(-fsanitize=address,undefined)
endif()

include(CTest)
if(BUILD_TESTING)
  include(FetchContent)
  FetchContent_Declare(doctest
    GIT_REPOSITORY https://github.com/doctest/doctest.git
    GIT_TAG v2.4.12
    GIT_SHALLOW TRUE
    SYSTEM)
  FetchContent_MakeAvailable(doctest)
  # Include the real standard headers instead of doctest's forward declarations of std types,
  # which recent MSVC rejects (C5285).
  target_compile_definitions(doctest_with_main PUBLIC DOCTEST_CONFIG_USE_STD_HEADERS)
  # doctest 2.4.12 includes <ciso646>, which libstdc++ 15 flags with #warning under C++20; Clang
  # reports it even through a system include. Only test executables link doctest.
  if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(doctest_with_main PUBLIC "-Wno-#warnings")
  endif()
endif()

add_subdirectory(physics)
add_subdirectory(replay)
