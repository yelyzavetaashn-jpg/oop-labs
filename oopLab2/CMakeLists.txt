
cmake_minimum_required(VERSION 3.16)

project(oopLab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)


qt_add_executable(oopLab2
    main.cpp
    mainwindow.h
    mainwindow.cpp

    # Базовий клас фігур
    shape.h
    shape.cpp

    # Клас крапки
    point.h
    point.cpp

    # Клас лінії
    line.h
    line.cpp

    # Клас прямокутника
    rectangle.h
    rectangle.cpp

    # Клас еліпса
    ellipse.h
    ellipse.cpp

    # Робоча область графічного редактора
    drawingwidget.h
    drawingwidget.cpp
)


target_link_libraries(oopLab2 PRIVATE Qt6::Widgets)
