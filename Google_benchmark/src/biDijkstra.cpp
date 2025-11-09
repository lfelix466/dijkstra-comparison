#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <numeric>
#include <chrono>
#include <filesystem>
#include <algorithm>
#include "../library/utils.h"

using namespace std;
namespace fs = std::filesystem;

const double INF = numeric_limits<double>::infinity();

bool relax_dijkstra(
    vector<double>& dist_A, 
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_A, 
    const vector<double>& dist_B, 
    const priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_B,
    double& min_dist, 
    const vector<vector<pair<double, int>>>& graph) {
    if (heap_A.empty()) return false;

    auto [du, u] = heap_A.top();
    heap_A.pop();

    // Se já encontramos um caminho menor, podemos parar
    if (du > dist_A[u]) return true;

    // Relaxa vizinhos
    for (auto [w, v] : graph[u]) {
        double nd = du + w;
        if (nd < dist_A[v]) {
            dist_A[v] = nd;
            heap_A.push({nd, v});
        }

        // Se o outro lado já visitou v, verificamos caminho completo
        if (dist_B[v] != INF) {
            double candidate = nd + dist_B[v];
            if (candidate < min_dist) {
                min_dist = candidate;
            }
        }
    }

    return true;
}

double dijkstra_bidirectional(int n, int source, int dest,
                              const vector<vector<pair<double, int>>> &graph) {
    if (source == dest) return 0.0;
    
    // Estruturas para busca a partir do source
    vector<double> dist_f(n, INF);
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> heap_f;
    dist_f[source] = 0.0;
    heap_f.push({0.0, source});
    
    // Estruturas para a busca a partir do destination
    vector<double> dist_b(n, INF);
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> heap_b;
    dist_b[dest] = 0.0;
    heap_b.push({0.0, dest});

    double min_dist = INF; 
    
    while (!heap_f.empty() && !heap_b.empty()) {
        if (min_dist <= heap_f.top().first + heap_b.top().first) {
            break; 
        }
        
        // relaxar heap com melhor prioridade
        if (heap_f.top().first < heap_b.top().first) {
             if (!relax_dijkstra(dist_f, heap_f, dist_b, heap_b, min_dist, graph)) break;
        } else {
             if (!relax_dijkstra(dist_b, heap_b, dist_f, heap_f, min_dist, graph)) break;
        }
    }

    return min_dist;
}