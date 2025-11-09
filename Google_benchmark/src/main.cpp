#include <benchmark/benchmark.h>
#include "../library/dijkstra.h"
#include "../library/dialDijkstra.h"
#include "../library/biDijkstra.h"
#include "../library/biDialDijkstra.h"
#include <vector>
#include <iostream>

using namespace std;

static void BM_Dijkstra(benchmark::State& state) {
    int n, m, s, d;
    std::vector<std::vector<std::pair<double,int>>> graph;
    create_graph(1, n, m, s, d, graph);

    for (auto _ : state) {
        benchmark::DoNotOptimize(dijkstra(n, s, d, graph));
    }

    state.SetLabel("n=" + std::to_string(n) + 
                  " m=" + std::to_string(2*m) + 
                  " s=" + std::to_string(s) + 
                  " d=" + std::to_string(d));
}

static void BM_DijkstraDial(benchmark::State& state) {
    int n, m, s, d, max_weight;
    std::vector<std::vector<std::pair<int,int>>> graph_int;
    create_graph_converted(1, n, m, s, d, graph_int, max_weight);

    for (auto _ : state) {
        benchmark::DoNotOptimize(dijkstra_dial(n, s, d, graph_int, max_weight));
    }

    state.SetLabel("n=" + std::to_string(n) + 
                  " m=" + std::to_string(2*m) + 
                  " s=" + std::to_string(s) + 
                  " d=" + std::to_string(d));
}

static void BM_BidirectionalDijkstra(benchmark::State& state) { 
    int n, m, s, d;
    vector<vector<pair<double,int>>> graph;
    create_graph(1, n, m, s, d, graph);

    for (auto _ : state) {
        benchmark::DoNotOptimize(dijkstra_bidirectional(n, s, d, graph));
    }

    state.SetLabel("n=" + to_string(n) + 
                   " m=" + to_string(2*m) + 
                   " s=" + to_string(s) + 
                   " d=" + to_string(d));
}

static void BM_BidirectionalDijkstraDial(benchmark::State& state) {
    int n, m, s, d, max_weight;
    vector<vector<pair<int,int>>> graph_int;
    create_graph_converted(1, n, m, s, d, graph_int, max_weight);

    for (auto _ : state) {
        benchmark::DoNotOptimize(bidirectional_dijkstra_dial(n, s, d, graph_int, max_weight));
    }

    state.SetLabel("n=" + to_string(n) + 
                   " m=" + to_string(2*m) + 
                   " s=" + to_string(s) + 
                   " d=" + to_string(d));
                   
}

BENCHMARK(BM_Dijkstra)->Name("Dijkstra")->Iterations(100)->Unit(benchmark::kNanosecond)->UseRealTime();
BENCHMARK(BM_DijkstraDial)->Name("DijkstraDial")->Iterations(100)->Unit(benchmark::kNanosecond)->UseRealTime();
BENCHMARK(BM_BidirectionalDijkstra)->Name("BidirectionalDijkstra")->Iterations(100)->Unit(benchmark::kNanosecond)->UseRealTime();
BENCHMARK(BM_BidirectionalDijkstraDial)->Name("BidirectionalDijkstraDial")->Iterations(100)->Unit(benchmark::kNanosecond)->UseRealTime();

BENCHMARK_MAIN();
