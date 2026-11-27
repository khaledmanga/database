cmake_minimum_required(VERSION 3.17)

project(database VERSION 0.1.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
include(GNUInstallDirs)

add_subdirectory(src)

option(RADIODB_BUILD_CLI "Build the database CLI" ON)
if(RADIODB_BUILD_CLI)
  add_subdirectory(cli)
endif()