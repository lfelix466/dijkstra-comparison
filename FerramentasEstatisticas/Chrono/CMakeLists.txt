cmake_minimum_required(VERSION 3.10)
project(GeradorGrafos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# -------------------------------------------------------------------
# Colocar executáveis dois níveis acima do build (../..)
# Sem pastas Debug/Release
# -------------------------------------------------------------------
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/..)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_BINARY_DIR}/..)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_BINARY_DIR}/..)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELWITHDEBINFO ${CMAKE_BINARY_DIR}/..)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_MINSIZEREL ${CMAKE_BINARY_DIR}/..)

# -----------------------------
# Executáveis normais
# -----------------------------
add_executable(graphgen_exec graphgen.cpp)
add_executable(lerOuts_exec lerOuts.cpp)
add_executable(dijkstra_exec dijkstra.cpp)
add_executable(dialdijkstra_exec dialDijkstra.cpp)
add_executable(bidijkstra_exec biDijkstra.cpp)
add_executable(bidialdijkstra_exec biDialDijkstra.cpp)

# -----------------------------
# Executável com GUROBI 
# -----------------------------
set(GUROBI_HOME "C:/gurobi1300/win64")
include_directories(${GUROBI_HOME}/include)
link_directories(${GUROBI_HOME}/lib)

add_executable(plshortest_exec plShortestPath.cpp)

target_link_libraries(plshortest_exec
    gurobi_c++md2017
    gurobi130
)
