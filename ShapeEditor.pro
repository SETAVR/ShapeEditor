QT += widgets
CONFIG += c++17 console
CONFIG -= app_bundle
TEMPLATE = app
TARGET = ShapeEditor
SOURCES += main.cpp mainwindow.cpp drawingcanvas.cpp
HEADERS += mainwindow.h drawingcanvas.h shape.h
msvc:QMAKE_CXXFLAGS += /utf-8
