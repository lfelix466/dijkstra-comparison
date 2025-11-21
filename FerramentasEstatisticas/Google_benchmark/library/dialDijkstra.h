#ifndef DIAL_DIJKSTRA_H
#define DIAL_DIJKSTRA_H

#include <vector>
#include <deque>
#include <utility>
#include "utils.h"

// Protótipos do Dijkstra Dial
int dijkstra_dial(int n, int source, int dest,
                  const vector<vector<pair<int, int>>> &graph,
                  int max_weight);

#endif
