#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>
#include <utility>

using namespace std;

// Funções de arquivo
string get_input_file(int x);
string get_input_file_alt(int x);

// Função para criar grafo
void create_graph(int x, int &n, int &m, int &s, int &d, std::vector<std::vector<std::pair<double,int>>> &graph);

// Função para criar grafo convertido (peso int)
void create_graph_converted(int x, int &n, int &m, int &s, int &d,
                            std::vector<std::vector<std::pair<int,int>>> &graph,
                            int &max_weight);

void create_graph(int x, int &n, int &m, int &s, int &d, vector<vector<pair<double,int>>> &graph);

#endif // UTILS_H
