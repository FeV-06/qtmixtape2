cmake_minimum_required(VERSION 3.16)

project(MixtapeMakerQt LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Qt's automatic MOC, UIC, RCC
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(MixtapeMakerQt
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mixtapemaker.cpp
    mixtapemaker.h
)

target_link_libraries(MixtapeMakerQt PRIVATE Qt6::Widgets)
