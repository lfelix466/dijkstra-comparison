#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <filesystem>

using namespace std;

// ===============================================================
//  DIJKSTRA
// ===============================================================

double dijkstra(int n, int source, int dest, const vector<vector<pair<double,int>>> &graph) {
    const double INF = numeric_limits<double>::infinity();

    vector<double> dist(n, INF);
    dist[source] = 0.0;

    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();

        if (du > dist[u]) continue;

        for (auto [w, v] : graph[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }

    return dist[dest];
}