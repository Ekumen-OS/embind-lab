cmake_minimum_required(VERSION 3.16)
project(CarWashWasmTutorial)

if(NOT EMSCRIPTEN)
  message(FATAL_ERROR "This project must be built with Emscripten (emcmake / emcc).")
endif()

add_executable(car_wash car_wash.cc)

target_include_directories(car_wash PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../..
)

target_compile_options(car_wash PRIVATE -fexceptions)
target_link_options(car_wash PRIVATE
    -lembind
    -sALLOW_MEMORY_GROWTH=1
    -sMODULARIZE=1
    -sEXPORT_NAME=loadCarWash
)
