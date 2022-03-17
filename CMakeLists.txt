cmake_minimum_required(VERSION 3.9.1)

project(face)

set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -O2")

# ONNX include directory
include_directories("/home/nima/Documents/bsc_project/bsc-project/onnxGPU")

# Object file directory
link_directories("/home/nima/Documents/bsc_project/bsc-project/onnxGPU/lib")

add_executable(${PROJECT_NAME} main.cpp)

# Linking with ONNX:
target_link_libraries(${PROJECT_NAME} -lonnxruntime)
