#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>
#include <string>
#include "utils.h"

double dijkstra(int n, int source, int dest, const std::vector<std::vector<std::pair<double,int>>> &graph);

#endif