cmake_minimum_required(VERSION 3.10)
project(KTreeProject LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(-w -fcompare-debug-second)

set(COMMON_SOURCES
    src/basic.cpp
    src/bitrankw32int.cpp
    src/kTree.cpp
    src/Count.cpp
    src/knnIR.cpp
)


include(FetchContent)
FetchContent_Declare(
  pybind11
  GIT_REPOSITORY https://github.com/pybind/pybind11.git
  GIT_TAG        v2.13.1 
)
FetchContent_MakeAvailable(pybind11)

pybind11_add_module(_knnIR src/python_wrapper.cpp ${COMMON_SOURCES})
target_link_libraries(_knnIR PRIVATE m)

set_target_properties(_knnIR PROPERTIES
    LIBRARY_OUTPUT_DIRECTORY "${CMAKE_SOURCE_DIR}/python_pkg/"
)