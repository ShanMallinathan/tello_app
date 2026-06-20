cmake_minimum_required(VERSION 3.21)

project(TelloQtController VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Network Multimedia MultimediaWidgets)

qt_add_executable(tello_app
    src/main.cpp
    src/mainwindow.cpp
    src/mainwindow.h
    src/telloclient.cpp
    src/telloclient.h
    src/tellostate.cpp
    src/tellostate.h
)

target_link_libraries(tello_app
    PRIVATE
        Qt6::Core
        Qt6::Gui
        Qt6::Widgets
        Qt6::Network
        Qt6::Multimedia
        Qt6::MultimediaWidgets
)

target_compile_definitions(tello_app PRIVATE QT_NO_KEYWORDS)

install(TARGETS tello_app RUNTIME DESTINATION bin)
