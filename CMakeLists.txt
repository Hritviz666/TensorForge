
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

list(APPEND CMAKE_PREFIX_PATH "C:/msys64/ucrt64")

include_directories(${PROJECT_SOURCE_DIR}/include)

if(BUILD_TESTING)

    find_package(GTest CONFIG REQUIRED)

    add_executable(tensorforge_lexer_tests
        src/lexer/Token.cpp
        src/lexer/Lexer.cpp
        tests/lexer/LexerTests.cpp
    )

    target_link_libraries(tensorforge_lexer_tests
        PRIVATE
        GTest::gtest_main
    )

    include(GoogleTest)

    gtest_discover_tests(tensorforge_lexer_tests)

endif()
