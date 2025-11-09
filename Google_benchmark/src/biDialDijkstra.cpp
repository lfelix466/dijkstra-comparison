#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <string>
#include <limits>
#include <numeric>
#include <chrono>
#include <filesystem>
#include <cmath>
#include <algorithm>

using namespace std;
namespace fs = std::filesystem;
const int INF = numeric_limits<int>::max();

bool relax_dial(
    vector<int>& dist_A,
    vector<deque<int>>& buckets_A,
    const vector<int>& dist_B,
    int& idx_A,
    int& min_dist,
    const vector<vector<pair<int, int>>>& graph,
    int max_weight) {
    
    // Encontra o próximo balde não vazio
    while (idx_A < buckets_A.size() && buckets_A[idx_A].empty()) {
        idx_A++;
    }
    
    // Se não há mais vértices para processar
    if (idx_A >= buckets_A.size()) {
        return false;
    }
    
    // Remove o vértice do balde atual
    int u = buckets_A[idx_A].front();
    buckets_A[idx_A].pop_front();
    
    // Para cada vizinho do vértice u
    for (const auto& edge : graph[u]) {
        int weight = edge.first;
        int v = edge.second;
        
        // Relaxamento da aresta
        int new_dist = dist_A[u] + weight;
        
        if (new_dist < dist_A[v]) {
            // Remove v do balde antigo se já estava em algum
            if (dist_A[v] != INF) {
                int old_bucket = dist_A[v] % (max_weight + 1);
                auto it = find(buckets_A[old_bucket].begin(), buckets_A[old_bucket].end(), v);
                if (it != buckets_A[old_bucket].end()) {
                    buckets_A[old_bucket].erase(it);
                }
            }
            
            // Atualiza a distância e adiciona ao novo balde
            dist_A[v] = new_dist;
            int new_bucket = new_dist % (max_weight + 1);
            buckets_A[new_bucket].push_back(v);
            
            // Atualiza a menor distância se encontrou interseção
            if (dist_B[v] != INF) {
                int total_dist = dist_A[v] + dist_B[v];
                if (total_dist < min_dist) {
                    min_dist = total_dist;
                }
            }
        }
    }
    
    return true;
}

int bidirectional_dijkstra_dial(int n, int source, int dest,
                                 const vector<vector<pair<int, int>>> &graph,
                                 int max_weight) {
    if (source == dest) return 0;

    // Estruturas para busca a partir do source
    vector<int> dist_f(n, INF);
    vector<deque<int>> buckets_f(max_weight + 1); 
    dist_f[source] = 0;
    buckets_f[0].push_back(source);

    // Estruturas para a busca a partir do destination
    vector<int> dist_b(n, INF);
    vector<deque<int>> buckets_b(max_weight + 1); 
    dist_b[dest] = 0;
    buckets_b[0].push_back(dest);
    
    int min_dist = INF; 
    int idx_f = 0;
    int idx_b = 0;

    // Alterna as buscas. O algoritmo para quando min_dist <= idx_f + idx_b.
    while (min_dist > idx_f + idx_b) {
        
        // Expande a busca que está na menor fronteira
        if (idx_f <= idx_b) {
            if (!relax_dial(dist_f, buckets_f, dist_b, idx_f, min_dist, graph, max_weight)) break;
        } else {
            if (!relax_dial(dist_b, buckets_b, dist_f, idx_b, min_dist, graph, max_weight)) break;
        }
    }

    return min_dist;
}