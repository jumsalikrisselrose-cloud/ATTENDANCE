cmake_minimum_required(VERSION 3.16)
project(ATTENDANCE LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

# This creates your app using your code and the sqlite file
add_executable(ATTENDANCE main.cpp sqlite3.c)

# THIS IS THE FIX: It tells Qt to look in your folder for sqlite3.h
target_include_directories(ATTENDANCE PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

target_link_libraries(ATTENDANCE PRIVATE Qt6::Widgets)
