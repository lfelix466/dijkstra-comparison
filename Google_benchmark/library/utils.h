#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <deque>
#include <utility>

std::string get_input_file(int x);
void create_graph(int x, int &n, int &m, int &s, int &d,
                  std::vector<std::vector<std::pair<double,int>>> &graph);
void create_graph_converted(int x, int &n, int &m, int &s, int &d,
                            std::vector<std::vector<std::pair<int,int>>> &graph, int &max_weight);

#endif
