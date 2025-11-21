#ifndef GRAPH_DIAL_H
#define GRAPH_DIAL_H

#include <vector>
#include <deque>
#include <utility>

// Função auxiliar para relaxamento na Dial Bidirectional Dijkstra
bool relax_dial(
    std::vector<int>& dist_A,
    std::vector<std::deque<int>>& buckets_A,
    const std::vector<int>& dist_B,
    size_t& idx_A,
    int& min_dist,
    const std::vector<std::vector<std::pair<int, int>>>& graph,
    int max_weight);

// Função principal de Dijkstra bidirecional usando Dial
int bidirectional_dijkstra_dial(
    int n,
    int source,
    int dest,
    const std::vector<std::vector<std::pair<int, int>>>& graph,
    int max_weight);

#endif // GRAPH_DIAL_H
