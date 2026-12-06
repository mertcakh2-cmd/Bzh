
cmake_minimum_required(VERSION 3.16)

project(BZH
    VERSION 0.1.0
    DESCRIPTION "BZH Programming Language"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(bzh
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/interpreter.cpp
)

target_include_directories(bzh PRIVATE src)

if(MSVC)
    target_compile_options(bzh PRIVATE /W4)
else()
    target_compile_options(bzh PRIVATE
        -Wall
        -Wextra
        -pedantic
    )
endif()

enable_testing()

add_test(
    NAME bzh_smoke
    COMMAND bzh
    "${CMAKE_CURRENT_SOURCE_DIR}/tests/smoke.bzh"
)

install(TARGETS bzh
    RUNTIME DESTINATION bin
)
