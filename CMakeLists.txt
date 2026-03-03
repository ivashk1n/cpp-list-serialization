cmake_minimum_required(VERSION 3.15)

project(LinkedListSerialization LANGUAGES CXX)

# Используем C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include-директория для заголовков
include_directories(src)

# Основной исполняемый файл (main.cpp + serializer.cpp)
set(SRC_MAIN
    src/main.cpp
    src/serializer.cpp
)
add_executable(LinkedListSerialization ${SRC_MAIN})

message(STATUS "Сборка завершена.")

