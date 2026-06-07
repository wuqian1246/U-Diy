cmake_minimum_required(VERSION 3.16)
project(U-Diy VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets Charts)

add_executable(U-Diy
    src/main.cpp
    src/mainwindow.cpp
    src/visualizationpage.cpp
    src/iconcustompage.cpp
    src/usbmanager.cpp
)

target_include_directories(U-Diy PRIVATE src)
target_link_libraries(U-Diy PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::Charts)
