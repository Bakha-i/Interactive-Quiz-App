cmake_minimum_required(VERSION 3.20)
set(QT_FORCE_MIN_CMAKE_VERSION_FOR_USING_QT 3.20)
project(QuizApp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_PREFIX_PATH "C:/Qt/6.11.0/mingw_64")
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)
include_directories(include)

add_executable(QuizApp
    src/main.cpp
    src/Question.cpp
    src/Player.cpp
    src/GameManager.cpp
    src/LoginWindow.cpp
    src/MainWindow.cpp
    src/AdminWindow.cpp
    include/Question.h
    include/Player.h
    include/GameManager.h
    include/LoginWindow.h
    include/MainWindow.h
    include/AdminWindow.h
    include/LoginWindow.ui
    include/MainWindow.ui
    include/AdminWindow.ui
)

target_link_libraries(QuizApp PRIVATE Qt6::Widgets)