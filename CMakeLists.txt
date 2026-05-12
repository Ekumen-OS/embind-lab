cmake_minimum_required(VERSION 3.16)
project(CarWashWasmTutorial LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT EMSCRIPTEN)
  message(FATAL_ERROR "This project must be built with Emscripten (emcmake / emcc) for the WASM bindings tutorial.")
endif()

# Set output directory to match app/ folder where index.html expects the bundle
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/dist")

# Emscripten linker flags for the bindings module
set(EMCC_LINKER_FLAGS
    "--bind"
    "-s ASSERTIONS=1"
    "-s ALLOW_MEMORY_GROWTH=1"
    "-s MODULARIZE=1"
    "-s EXPORT_ES6=1"
    "-s EXPORT_NAME=loadCarWash"
    "--emit-tsd car_wash.d.ts"
    "-fexceptions"
    "-gsource-map"
    "-g"
)
string(REPLACE ";" " " EMCC_LINKER_FLAGS_STR "${EMCC_LINKER_FLAGS}")

# Create the independent C++ STATIC library target matching MuJoCo core
add_library(car_wash STATIC
    "cpp_app/car_wash.cc"
)
target_include_directories(car_wash PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../..
)
target_compile_options(car_wash PRIVATE -fexceptions)

# Create the WebAssembly proxy binding executable target
add_executable(car_wash_bundle "bindings.cc")

# Link the static library into the bindings executable
target_link_libraries(car_wash_bundle PRIVATE car_wash)

# Set include directories for local header paths
target_include_directories(car_wash_bundle PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/../..
)

# Pass required exception handling to compile options
target_compile_options(car_wash_bundle PRIVATE -fexceptions)

# Set Emscripten linker properties and output name
set_target_properties(car_wash_bundle PROPERTIES
    LINK_FLAGS "${EMCC_LINKER_FLAGS_STR}"
    OUTPUT_NAME "car_wash"
)
