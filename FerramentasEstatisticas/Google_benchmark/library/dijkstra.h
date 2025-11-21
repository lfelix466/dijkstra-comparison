#ifndef DIJKSTRA_H
#define DIJKSTRA_H

#include <vector>
#include <utility>

// Retorna a distância mínima do source para dest
double dijkstra(int n, int source, int dest, const std::vector<std::vector<std::pair<double,int>>> &graph);

#endif // DIJKSTRA_H
