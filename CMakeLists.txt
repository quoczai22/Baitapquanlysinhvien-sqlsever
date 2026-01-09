cmake_minimum_required(VERSION 3.19)
project(MyQtApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets Sql)

qt_standard_project_setup()

qt_add_executable(MyQtApp
    WIN32 MACOSX_BUNDLE
    main.cpp
    giaodiendangnhap.cpp
    giaodiendangnhap.h
    giaodiendangnhap.ui
    giaodienquanly.cpp
    giaodienquanly.h
    giaodienquanly.ui
    database.h
    database.cpp
)

target_link_libraries(MyQtApp
    PRIVATE
        Qt6::Core
        Qt6::Widgets
        Qt6::Sql
)
