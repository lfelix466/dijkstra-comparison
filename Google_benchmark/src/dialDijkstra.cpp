#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <cmath>
#include <limits>
#include <chrono>
#include <numeric>
#include <filesystem>
#include <string>
#include "../library/utils.h"
using namespace std;
namespace fs = std::filesystem;

double dijkstra_dial(int n, int source, int dest,
                     const vector<vector<pair<int, int>>> &graph,
                     int max_weight) {
    const int INF = numeric_limits<int>::max();
    vector<int> dist(n, INF);
    dist[source] = 0;

    vector<deque<int>> buckets(max_weight + 1);
    buckets[0].push_back(source);

    int current_bucket = 0;
    int visited_count = 0;

    while (visited_count < n) {
        if (buckets[current_bucket].empty()) {
            current_bucket = (current_bucket + 1) % (max_weight + 1);
            continue;
        }

        int u = buckets[current_bucket].front();
        buckets[current_bucket].pop_front();
        visited_count++;

        for (auto &[w, v] : graph[u]) {
            int new_dist = dist[u] + w;
            if (new_dist < dist[v]) {
                dist[v] = new_dist;
                int bucket_index = new_dist % (max_weight + 1);
                buckets[bucket_index].push_back(v);
            }
        }
    }

    return dist[dest] == INF ? -1 : dist[dest];
}