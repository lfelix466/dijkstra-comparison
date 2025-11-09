#ifndef BIDIRECTIONAL_DIAL_DIJKSTRA_H
#define BIDIRECTIONAL_DIAL_DIJKSTRA_H

#include <vector>
#include <string>
#include <deque>
#include "utils.h"

using namespace std;

bool relax_dial(vector<int>& dist_A, vector<deque<int>>& buckets_A,
                const vector<int>& dist_B, int& idx_A, int& min_dist,
                const vector<vector<pair<int,int>>>& graph, int max_weight);

int bidirectional_dijkstra_dial(int n, int source, int dest,
                                const vector<vector<pair<int,int>>>& graph, int max_weight);

#endif
