
cmake_minimum_required(VERSION 3.16)

project(Object3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

qt_add_executable(Object3
    main.cpp
)

target_link_libraries(Object3 PRIVATE
    Qt6::Widgets
    Qt6::Network
)
