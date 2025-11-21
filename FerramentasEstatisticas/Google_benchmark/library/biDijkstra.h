#ifndef BIDIRECTIONAL_DIJKSTRA_H
#define BIDIRECTIONAL_DIJKSTRA_H

#include <vector>
#include <utility>   // para std::pair
#include <queue>     // para std::priority_queue

// Protótipo da função de Dijkstra bidirecional
// n: número de vértices
// source: vértice de origem
// dest: vértice de destino
// graph: grafo representado como lista de adjacência, onde cada par é (peso, vizinho)
double dijkstra_bidirectional(int n, int source, int dest,
                              const std::vector<std::vector<std::pair<double, int>>> &graph);

bool relax_dijkstra(
    vector<double>& dist_A, 
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_A, 
    const vector<double>& dist_B, 
    double& min_dist, 
    const vector<vector<pair<double, int>>>& graph);

#endif // BIDIRECTIONAL_DIJKSTRA_H
