cmake_minimum_required(VERSION 3.21)

# Название проекта — можно поменять
project(StatsOverlay VERSION 1.0.0)

# Подключаем Geode SDK
if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR "Не найден GEODE_SDK. Установи Geode CLI и SDK: https://docs.geode-sdk.org/getting-started/")
else()
    message(STATUS "Найден Geode SDK: $ENV{GEODE_SDK}")
    include($ENV{GEODE_SDK}/CMakeLists.txt)
endif()

file(GLOB SOURCES
    src/*.cpp
)

add_library(${PROJECT_NAME} SHARED ${SOURCES})

# Подключаем сам Geode
setup_geode_mod(${PROJECT_NAME})
