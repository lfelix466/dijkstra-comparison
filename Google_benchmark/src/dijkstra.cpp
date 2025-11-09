#include "../library/dijkstra.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <filesystem>
#include <numeric>
#include "../library/utils.h"
using namespace std;
namespace fs = std::filesystem;

double dijkstra(int n, int source, int dest, const vector<vector<pair<double,int>>> &graph) {
const double INF = numeric_limits<double>::infinity();

    vector<double> dist(n, INF);
    vector<int> parent(n, -1);
    dist[source] = 0.0;

    // Min-heap: (distância, vértice)
    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();

        // Ignora vértices já otimizados
        if (du > dist[u]) continue;

        // Para cada vizinho v de u
        for (auto [w, v] : graph[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    // Retorna a distância mínima até o destino
    return dist[dest];
}

