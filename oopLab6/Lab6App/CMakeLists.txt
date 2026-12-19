
cmake_minimum_required(VERSION 3.16)

project(Lab6App LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Network)

qt_add_executable(Lab6App
    main.cpp
)

target_link_libraries(Lab6App PRIVATE
    Qt6::Widgets
    Qt6::Network
)
