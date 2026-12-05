QT += widgets
CONFIG += c++17
CONFIG -= app_bundle

TARGET = ShapeEditor
TEMPLATE = app

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    drawingcanvas.cpp

HEADERS += \
    mainwindow.h \
    drawingcanvas.h \
    shape.h
