cmake_minimum_required(VERSION 3.18)

project(email-parser)

set(CMAKE_AUTOMOC ON)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}")
list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../cmake")

# Finding Qt libraries
find_package(QT NAMES Qt6)
message(STATUS "Qt major version: ${QT_VERSION_MAJOR}")
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core Widgets REQUIRED)

find_package(CURL REQUIRED)

include(avm-widgets)

# Getting CMake system name
string(TOLOWER "${CMAKE_SYSTEM_NAME}" SYSTEM_NAME)

if(SYSTEM_NAME STREQUAL "linux")
    message(STATUS "Compiling for linux")
elseif(SYSTEM_NAME STREQUAL "windows")
    message(STATUS "Compiling for windows")
else()
    message(STATUS "Compiling for unknown")
endif()

add_executable(${PROJECT_NAME} main.cpp
    mainwindow.h mainwindow.cpp
    mailgetter.h mailgetter.cpp)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt6::Core Qt6::Widgets avm-widgets CURL::libcurl)
