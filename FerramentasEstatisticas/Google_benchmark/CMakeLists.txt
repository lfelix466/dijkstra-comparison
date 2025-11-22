cmake_minimum_required(VERSION 3.15)
project(MeuProjetoBenchmark CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# Desabilita testes internos do Benchmark para evitar erros com GoogleTest
set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "Disable benchmark tests" FORCE)

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/../..)

# Para multi-config (Visual Studio, etc.)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_BINARY_DIR})
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_BINARY_DIR})

FetchContent_Declare(
    benchmark
    GIT_REPOSITORY https://github.com/google/benchmark.git
    GIT_TAG v1.7.1
    SOURCE_DIR ${BENCHMARK_SOURCE_DIR}
)

FetchContent_MakeAvailable(benchmark)

add_library(library
    src/utils.cpp
    src/dijkstra.cpp
    src/biDijkstra.cpp
    src/dialDijkstra.cpp
    src/biDialDijkstra.cpp
)

target_include_directories(library PUBLIC
    ${CMAKE_SOURCE_DIR}/src
    ${CMAKE_SOURCE_DIR}/library
)

add_executable(run_benchmarks
    src/main.cpp
)

target_link_libraries(run_benchmarks
    PRIVATE library benchmark::benchmark
)
