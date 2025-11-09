#ifndef BIDIRECTIONAL_DIJKSTRA_H
#define BIDIRECTIONAL_DIJKSTRA_H

#include <vector>
#include <string>
#include <queue>
#include <utility>
#include "utils.h"

using namespace std;

bool relax_dijkstra(
    vector<double>& dist_A, 
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_A, 
    const vector<double>& dist_B, 
    const priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_B,
    double& min_dist, 
    const vector<vector<pair<double, int>>>& graph);

double dijkstra_bidirectional(int n, int source, int dest,
                              const vector<vector<pair<double, int>>>& graph);

#endif 
