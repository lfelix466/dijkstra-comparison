#ifndef DIAL_DIJKSTRA_H
#define DIAL_DIJKSTRA_H

#include <vector>
#include <string>
#include "utils.h"

double dijkstra_dial(int n, int source, int dest,
                     const std::vector<std::vector<std::pair<int,int>>> &graph,
                     int max_weight);

#endif
