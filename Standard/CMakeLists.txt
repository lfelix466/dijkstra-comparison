cmake_minimum_required(VERSION 3.10)
project(GeradorGrafos LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# add_executable(GeradorGrafos graphgen.cpp)
add_executable(GeradorGrafos dijkstra.cpp)
# add_executable(GeradorGrafos dialDijkstra.cpp)
# add_executable(GeradorGrafos biDijkstra.cpp)
# add_executable(GeradorGrafos biDialDijkstra.cpp)