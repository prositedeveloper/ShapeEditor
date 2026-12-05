cmake_minimum_required(VERSION 3.16)

project(ShapeEditor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(ShapeEditor
    main.cpp
    mainwindow.cpp
    mainwindow.h
    drawingcanvas.cpp
    drawingcanvas.h
    shape.h
)

target_link_libraries(ShapeEditor PRIVATE Qt6::Widgets)
