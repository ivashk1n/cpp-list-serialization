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

# -----------------------
# Примечания:
# 1. Файл inlet.in должен лежать в корне проекта (рядом с main.cpp)
# 2. Все тесты выполняются внутри main через функцию RunSerializationTest()
# 3. Нет отдельного run_tests.exe и CTest, весь функционал интегрирован в основной exe
# 4. При запуске exe будут выполняться тесты, создание/сериализация списка и демонстрация работы




# -----------------------
# Примечания:
# 1. Файл inlet.in должен находиться в корне проекта.
# 2. При сборке в Visual Studio текущая рабочая директория для запуска программы
#    обычно Debug/ или Release/, поэтому inlet.in должен быть там или используйте абсолютный путь.
# 3. Структура проекта должна быть:

# Project/
# ├─ src/
# │   ├─ serializer.h
# │   ├─ serializer.cpp
# │   ├─ main.cpp
# │   └─ list_node.h
# ├─ tests/
# │   └─ test_serialization.cpp
# ├─ README.md
# ├─ inlet.in
# └─ CMakeLists.txt