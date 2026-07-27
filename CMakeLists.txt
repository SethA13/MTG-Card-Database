cmake_minimum_required(VERSION 3.20)
project(CardDatabase LANGUAGES CXX VERSION 0.0.1)


set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_CXX_EXTENSIONS Off)

set(CMAKE_CXX_COMPILER "/nix/store/pbqah1qk4b5y14fqinr1h8zvhqy71v81-gcc-wrapper-14.3.0/bin/g++")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -Wall -Wformat -fmax-errors=1 -fsanitize=address -fno-omit-frame-pointer -Wunused -Wunreachable-code")

# Clang fix
if(CMAKE_EXPORT_COMPILE_COMMANDS)
  set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES
    ${CMAKE_CXX_IMPLICIT_INCLUDE_DIRECTORIES})
endif()

# --- Output Directory ---
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/build/debug)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/lib)

# Set default build type if none specified
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  message(STATUS "Setting build type to 'Release' as none was specified.")
  set(CMAKE_BUILD_TYPE "Release" CACHE STRING "Choose the build type" FORCE)
  set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

# --- Option to control debug mode ---
option(DEBUG_MODE "Enable debug messages" ON)
if(CMAKE_BUILD_TYPE MATCHES "Release" OR CMAKE_BUILD_TYPE MATCHES "MinSizeRel")
  set(DEBUG_MODE OFF)
endif()

if(DEBUG_MODE)
  add_compile_definitions(DEBUG_MODE_ON=1)
  message(STATUS "Debug Mode: ON")
else()
  add_compile_definitions(DEBUG_MODE_ON=0)
  message(STATUS "Debug Mode: OFF")
endif()

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/cmake/modules)

find_package(PkgConfig REQUIRED)
find_package(imgui REQUIRED)
find_package(RInside REQUIRED)

set(LIBS
  RInside::RInside
  # libcurl
  imgui
  curl
  glfw
  GL
  GLU
  GLEW
  glut
)

set(SOURCES
)
# --- Include Directories ---
include_directories(
  ${CMAKE_CURRENT_SOURCE_DIR}/src/backend
  ${CMAKE_CURRENT_SOURCE_DIR}/src/frontend
)

# --- Executable ---
add_executable(${PROJECT_NAME}
  src/C++/frontend/imgui_window.cpp
  ${SOURCES}
)

# --- Link Dependencies ---
target_link_libraries(${PROJECT_NAME}
  PRIVATE
  ${LIBS}
)
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(${PROJECT_NAME} PRIVATE -include ${CMAKE_SOURCE_DIR}/include/utils/debug.hpp)
elseif(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /FI${CMAKE_SOURCE_DIR}/include/utils/debug.hpp)
else()
  message(WARNING "Compiler ${CMAKE_CXX_COMPILER_ID} may not support forced include of debug.hpp. Manual #include may be required.")
endif()

# --- Compiler Warnings (Platform Agnostic where possible) ---
set(COMMON_CXX_WARNINGS -Wall -Wextra -Wpedantic -Wshadow -Wnon-virtual-dtor -Wold-style-cast -Wcast-align -Wunused -Woverloaded-virtual -Wconversion -Wsign-conversion -Wnull-dereference -Wdouble-promotion -Wformat=2)

# Option to turn warnings into errors
option(SLG_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF) # Default to OFF

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
  target_compile_options(${PROJECT_NAME} PRIVATE ${COMMON_CXX_WARNINGS})
  if (CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE -Wthread-safety -Wimplicit-fallthrough)
  endif()
  if(SLG_WARNINGS_AS_ERRORS)
    target_compile_options(${PROJECT_NAME} PRIVATE -Werror)
    message(STATUS "GCC/Clang warnings will be treated as errors (-Werror).")
  endif()
elseif(MSVC)
  target_compile_options(${PROJECT_NAME} PRIVATE /W4 /permissive- /Zc:__cplusplus /Zc:preprocessor /Zc:throwingNew /EHsc)
  if(SLG_WARNINGS_AS_ERRORS)
    target_compile_options(${PROJECT_NAME} PRIVATE /WX)
    message(STATUS "MSVC warnings will be treated as errors (/WX).")
  endif()
endif()
