cmake_minimum_required(VERSION 3.16)

project(cpp_bigint_calculator LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(bigint_core
    src/BigInteger.cpp
    src/ExpressionEvaluator.cpp
    src/FileManager.cpp
)

target_include_directories(bigint_core PUBLIC src)

add_executable(bigint_calculator src/main.cpp)
target_link_libraries(bigint_calculator PRIVATE bigint_core)

include(CTest)
if(BUILD_TESTING)
    add_executable(bigint_tests tests/bigint_tests.cpp)
    target_link_libraries(bigint_tests PRIVATE bigint_core)
    add_test(
        NAME bigint_tests
        COMMAND bigint_tests "${CMAKE_CURRENT_BINARY_DIR}"
    )
endif()

if(MSVC)
    target_compile_options(bigint_core PRIVATE /W4 /utf-8)
    target_compile_options(bigint_calculator PRIVATE /W4 /utf-8)
    if(BUILD_TESTING)
        target_compile_options(bigint_tests PRIVATE /W4 /utf-8)
    endif()
endif()
