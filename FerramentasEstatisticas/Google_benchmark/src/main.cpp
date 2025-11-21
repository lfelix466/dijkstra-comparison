#include <benchmark/benchmark.h>
#include <vector>
#include <iostream>
#include <string>

#include "utils.h"           // Contém get_input_file
#include "dijkstra.h"        // Contém a função dijkstra
#include "dialDijkstra.h"    // Contém dijkstra_dial
#include "biDijkstra.h"      // Contém dijkstra_bidirectional
#include "biDialDijkstra.h"       // Contém bidirectional_dijkstra_dial

using namespace std;

// =======================
// Benchmark Dijkstra normal
// =======================
static void BM_Dijkstra(benchmark::State& state) {
    int n, m, s, d;
    vector<vector<pair<double,int>>> graph;

    string filename = get_input_file(10);
    create_graph(10, n, m, s, d, graph);

    for (auto _ : state) {
        benchmark::DoNotOptimize(dijkstra(n, s, d, graph));
    }

    state.SetLabel("n=" + to_string(n) + 
                   " m=" + to_string(2*m) + 
                   " s=" + to_string(s) + 
                   " d=" + to_string(d));
}

// =======================
// Benchmark Bidirecional Dijkstra
// =======================
static void BM_BiDijkstra(benchmark::State& state) {
    int n, m, s, d, max_weight;
    vector<vector<pair<int,int>>> graph;

    create_graph_converted(10, n, m, s, d, graph, max_weight);

    for (auto _ : state) {
        benchmark::DoNotOptimize(bidirectional_dijkstra_dial(n, s, d, graph, max_weight));
    }

    state.SetLabel("n=" + to_string(n) +
                   " m=" + to_string(m) +
                   " s=" + to_string(s) +
                   " d=" + to_string(d));
}

// =======================
// Benchmark Dial Dijkstra
// =======================
static void BM_DialDijkstra(benchmark::State& state) {
    int n, m, s, d, max_weight;
    vector<vector<pair<int,int>>> graph;

    create_graph_converted(10, n, m, s, d, graph, max_weight);

    for (auto _ : state) {
        benchmark::DoNotOptimize(dijkstra_dial(n, s, d, graph, max_weight));
    }

    state.SetLabel("n=" + to_string(n) +
                   " m=" + to_string(m) +
                   " s=" + to_string(s) +
                   " d=" + to_string(d));
}

// =======================
// Benchmark Bidirectional Dijkstra normal
// =======================
static void BM_BidirectionalDijkstra(benchmark::State& state) {
    int n, m, s, d;
    vector<vector<pair<double,int>>> graph;

    string filename = get_input_file(10);
    create_graph(1, n, m, s, d, graph);

    for (auto _ : state) {
        benchmark::DoNotOptimize(dijkstra_bidirectional(n, s, d, graph));
    }

    state.SetLabel("n=" + to_string(n) + 
                   " m=" + to_string(2*m) + 
                   " s=" + to_string(s) + 
                   " d=" + to_string(d));
}

// =======================
// Benchmark Bidirectional Dial Dijkstra
// =======================
static void BM_BidirectionalDialDijkstra(benchmark::State& state) {
    int n, m, s, d, max_weight;
    vector<vector<pair<int,int>>> graph;

    create_graph_converted(10, n, m, s, d, graph, max_weight);

    for (auto _ : state) {
        benchmark::DoNotOptimize(bidirectional_dijkstra_dial(n, s, d, graph, max_weight));
    }

    state.SetLabel("n=" + to_string(n) +
                   " m=" + to_string(m) +
                   " s=" + to_string(s) +
                   " d=" + to_string(d));
}

// =======================
// Registrar benchmarks
// =======================
BENCHMARK(BM_Dijkstra)
    ->Name("Dijkstra")
    ->Iterations(100)
    ->Unit(benchmark::kNanosecond)
    ->UseRealTime();

BENCHMARK(BM_BiDijkstra)
    ->Name("BiDijkstra")
    ->Iterations(100)
    ->Unit(benchmark::kNanosecond)
    ->UseRealTime();

BENCHMARK(BM_DialDijkstra)
    ->Name("DialDijkstra")
    ->Iterations(100)
    ->Unit(benchmark::kNanosecond)
    ->UseRealTime();

BENCHMARK(BM_BidirectionalDijkstra)
    ->Name("BidirectionalDijkstra")
    ->Iterations(100)
    ->Unit(benchmark::kNanosecond)
    ->UseRealTime();

BENCHMARK(BM_BidirectionalDialDijkstra)
    ->Name("BidirectionalDialDijkstra")
    ->Iterations(100)
    ->Unit(benchmark::kNanosecond)
    ->UseRealTime();

// =======================
// Main
// =======================
BENCHMARK_MAIN();
