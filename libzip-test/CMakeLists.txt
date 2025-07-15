cmake_minimum_required(VERSION 3.18)

project(libzip-test)

# Finding Qt libraries
find_package(QT NAMES Qt6)
message(STATUS "Qt major version: ${QT_VERSION_MAJOR}")
find_package(Qt${QT_VERSION_MAJOR} COMPONENTS Core REQUIRED)

find_package(libzip 1.10 REQUIRED)

add_executable(libzip-test libzip-test.cpp ziputil.h ziputil.cpp)
target_link_libraries(libzip-test PRIVATE Qt6::Core libzip::zip)
