cmake_minimum_required(VERSION 3.10)
project(scba_radio_plugin C)

set(CMAKE_C_STANDARD 11)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/src)

add_library(scba_radio SHARED
    src/plugin.c
    src/dsp.c
)

target_compile_definitions(scba_radio PRIVATE _CRT_SECURE_NO_WARNINGS)
