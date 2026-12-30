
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

    target_link_libraries(tensorforge_lexer_tests PRIVATE GTest::gtest_main)

    add_executable(tensorforge_parser_tests
        src/lexer/Token.cpp
        src/lexer/Lexer.cpp
        src/parser/Parser.cpp
        tests/parser/ParserTests.cpp
    )

    target_link_libraries(tensorforge_parser_tests PRIVATE GTest::gtest_main)

    add_executable(tensorforge_semantic_tests
        src/lexer/Token.cpp
        src/lexer/Lexer.cpp
        src/parser/Parser.cpp
        src/semantic/Semantic.cpp
        tests/semantic/SemanticTests.cpp
    )

    target_link_libraries(tensorforge_semantic_tests PRIVATE GTest::gtest_main)

    add_executable(tensorforge_ir_tests
        src/lexer/Token.cpp
        src/lexer/Lexer.cpp
        src/parser/Parser.cpp
        src/ir/IR.cpp
        tests/ir/IRTests.cpp
    )

    target_link_libraries(tensorforge_ir_tests PRIVATE GTest::gtest_main)

    add_executable(tensorforge_constant_folding_tests
        src/lexer/Token.cpp
        src/lexer/Lexer.cpp
        src/parser/Parser.cpp
        src/ir/IR.cpp
        src/optimizer/Optimizer.cpp
        src/optimizer/ConstantFolding.cpp
        tests/optimizer/ConstantFoldingTests.cpp
    )

    target_link_libraries(tensorforge_constant_folding_tests PRIVATE GTest::gtest_main)

    add_executable(tensorforge_constant_propagation_tests
        src/lexer/Token.cpp
        src/lexer/Lexer.cpp
        src/parser/Parser.cpp
        src/ir/IR.cpp
        src/optimizer/Optimizer.cpp
        src/optimizer/ConstantPropagation.cpp
        tests/optimizer/ConstantPropagationTests.cpp
    )

    target_link_libraries(tensorforge_constant_propagation_tests PRIVATE GTest::gtest_main)

    add_executable(tensorforge_codegen_tests
        src/lexer/Token.cpp
        src/lexer/Lexer.cpp
        src/parser/Parser.cpp
        src/ir/IR.cpp
        src/codegen/CppCodeGenerator.cpp
        tests/codegen/CppCodeGeneratorTests.cpp
    )

    target_link_libraries(tensorforge_codegen_tests PRIVATE GTest::gtest_main)

    include(GoogleTest)

    gtest_discover_tests(tensorforge_lexer_tests)
    gtest_discover_tests(tensorforge_parser_tests)
    gtest_discover_tests(tensorforge_semantic_tests)
    gtest_discover_tests(tensorforge_ir_tests)
    gtest_discover_tests(tensorforge_constant_folding_tests)
    gtest_discover_tests(tensorforge_constant_propagation_tests)
    gtest_discover_tests(tensorforge_codegen_tests)

endif()
