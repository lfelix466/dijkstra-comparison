cmake_minimum_required(VERSION 3.15)
project(MeuProjetoBenchmark CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Adiciona o Google Benchmark como subdiretório
add_subdirectory(benchmark)

# Adiciona a biblioteca do Dijkstra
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

# Adiciona o executável de benchmark
add_executable(run_benchmarks
    src/main.cpp
)

target_link_libraries(run_benchmarks
    PRIVATE library benchmark::benchmark
)
