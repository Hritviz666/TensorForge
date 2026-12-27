
cmake_minimum_required(VERSION 3.20)

project(TensorForge
    VERSION 0.1.0
    DESCRIPTION "A Mini Tensor Compiler in C++"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

include_directories(${PROJECT_SOURCE_DIR}/include)
