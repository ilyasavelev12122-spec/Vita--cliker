cmake_minimum_required(VERSION 3.10)
project(vita-clicker)

# Указываем, где искать компилятор и библиотеки VitaSDK
set(VITASDK $ENV{VITASDK})
if(NOT VITASDK)
    set(VITASDK "/usr/local/vitasdk")
endif()

set(CMAKE_SYSTEM_NAME Generic)
set(CMAKE_C_COMPILER "${VITASDK}/bin/arm-vita-eabi-gcc")
set(CMAKE_CXX_COMPILER "${VITASDK}/bin/arm-vita-eabi-g++")

# Добавляем путь к библиотекам Виты
link_directories("${VITASDK}/arm-vita-eabi/lib")
link_directories("${VITASDK}/vita/lib")

include("${VITASDK}/share/vita.cmake" REQUIRED)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -fno-builtin")
add_executable(vita-clicker main.c)
target_link_libraries(vita-clicker SceCtrl SceKernel SceDisplay SceSysmodule)

vita_create_vpk(vita-clicker.vpk VITA_CLICKER vita-clicker)
