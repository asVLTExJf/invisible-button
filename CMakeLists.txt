cmake_minimum_required(VERSION 3.21)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

project(InvisibleButton VERSION 1.0.0)

# Автоматически находим все .cpp файлы в папке src
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp)

# Создаём библиотеку (мод) из найденных исходников
add_library(${PROJECT_NAME} SHARED ${SOURCES})

# Проверяем, что Geode SDK доступен (в GitHub Actions он будет установлен автоматически)
if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Unable to find Geode SDK! Please define GEODE_SDK environment variable.")
else()
    message(STATUS "Found Geode: $ENV{GEODE_SDK}")
endif()

# Подключаем Geode SDK
add_subdirectory($ENV{GEODE_SDK} ${CMAKE_CURRENT_BINARY_DIR}/geode)

# Финальная настройка мода: линковка, ресурсы и т.д.
setup_geode_mod(${PROJECT_NAME})