cmake_minimum_required(VERSION 3.25)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(overseas VERSION 0.1.0 LANGUAGES CXX C)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(OVERSEAS_BUILD_EXAMPLES "Build examples" ON)
option(OVERSEAS_BUILD_TESTS "Build tests" ON)
option(OVERSEAS_BUILD_TOOLS "Build tools" ON)

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Debug CACHE STRING "Choose type of build" FORCE)
endif()
set_property(CACHE CMAKE_BUILD_TYPE PROPERTY
STRINGS Debug Release RelWithDebInfo MinSizeRel)
message(STATUS "Build Type: ${CMAKE_BUILD_TYPE}")

cmake_host_system_information(RESULT CPU_NUMS QUERY NUMBER_OF_LOGICAL_CORES)
message(STATUS "CPU NUMS on current server is: ${CPU_NUMS}")
set(CMAKE_BUILD_PARALLEL_LEVEL ${CPU_NUMS})
message(STATUS "Compiler default work jobs: ${CMAKE_BUILD_PARALLEL_LEVEL}")

include(cmake/overseasOptions.cmake)

add_subdirectory(overseas)
if(OVERSEAS_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
if(OVERSEAS_BUILD_TOOLS)
  add_subdirectory(tools)
endif()
