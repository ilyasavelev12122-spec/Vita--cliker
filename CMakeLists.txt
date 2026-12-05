cmake_minimum_required(VERSION 3.10)
project(vita-clicker)

include("$ENV{VITASDK}/share/vita.cmake" REQUIRED)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -O3 -fno-builtin")
add_executable(vita-clicker main.c)
target_link_libraries(vita-clicker SceCtrl SceKernel SceDisplay SceSysmodule)

vita_create_vpk(vita-clicker.vpk VITA_CLICKER vita-clicker)
