cmake_minimum_required(VERSION 3.20)
project(ChessAnalyseEngine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(chessanalyse_core STATIC
    engine/src/bitboard.cpp
    engine/src/board.cpp
    engine/src/movegen.cpp
    engine/src/perft.cpp
)

target_include_directories(chessanalyse_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
)

if (MSVC)
    target_compile_options(chessanalyse_core PRIVATE /W4 /permissive-)
else()
    target_compile_options(chessanalyse_core PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()

add_executable(test_phase1 tests/test_phase1.cpp)
target_link_libraries(test_phase1 PRIVATE chessanalyse_core)
add_test(NAME Phase1PerftAndRules COMMAND test_phase1)
