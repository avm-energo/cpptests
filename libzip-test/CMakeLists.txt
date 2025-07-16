cmake_minimum_required(VERSION 3.18)

project(libzip-test)

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

# Finding Qt libraries
find_package(QT NAMES Qt6)
message(STATUS "Qt major version: ${QT_VERSION_MAJOR}")
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core REQUIRED)

# Getting CMake system name
string(TOLOWER "${CMAKE_SYSTEM_NAME}" SYSTEM_NAME)

if(SYSTEM_NAME STREQUAL "linux")
    message(STATUS "Compiling for linux")
    find_package(libzip 1.10 REQUIRED)
elseif(SYSTEM_NAME STREQUAL "windows")
    message(STATUS "Compiling for windows")
    include(zlib)
    include(libzip)
else()
    message(STATUS "Compiling for unknown")
endif()

add_executable(libzip-test libzip-test.cpp ziputil.h ziputil.cpp)
target_link_libraries(libzip-test PRIVATE Qt6::Core libzip::zip)

if(SYSTEM_NAME STREQUAL "windows")
    include(windeploy)
endif()
