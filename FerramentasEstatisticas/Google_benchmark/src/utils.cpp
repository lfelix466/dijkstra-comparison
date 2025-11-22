#include "utils.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <cmath> 

namespace fs = std::filesystem;
using namespace std;

string get_input_file(int x) {
    fs::create_directories("input");
    return "../input/graph_" + std::to_string(x) + ".txt";
}

string get_input_file_alt(int x) {
    fs::create_directories("input");
    string num = (x < 10 ? "0" : "") + std::to_string(x);
    return "../input/arq" + num + ".in";
}

void create_graph_converted(int x, int &n, int &m, int &s, int &d,
                            vector<vector<pair<int, int>>> &graph,
                            int &max_weight) 
{
    string file = get_input_file(x);
    ifstream f(file);

    if (!f.is_open()) {
        string alt_file = get_input_file_alt(x);
        f.open(alt_file);

        if (!f.is_open()) {
            cerr << "Erro ao abrir arquivos: " << file 
                 << " e " << alt_file << endl;
            exit(1);
        }
    }

    f >> n >> m >> s >> d;
    graph.assign(n, vector<pair<int,int>>());
    max_weight = 0;

    for (int i = 0; i < m; i++) {
        int u, v;
        double w;
        f >> u >> v >> w;

        int iw = static_cast<int>(round(w));

        graph[u].push_back({iw, v});
        graph[v].push_back({iw, u});

        if (iw > max_weight)
            max_weight = iw;
    }

    f.close();
}

void create_graph(int x, int &n, int &m, int &s, int &d, vector<vector<pair<double,int>>> &graph) {
    string file = get_input_file(x);
    ifstream f(file);

    if (!f.is_open()) {
        string alt_file = get_input_file_alt(x);
        f.open(alt_file);

        if (!f.is_open()) {
            cerr << "Erro ao abrir arquivos: " << file << " e " << alt_file << endl;
            exit(1);
        }
    }

    f >> n >> m >> s >> d;
    graph.assign(n, vector<pair<double,int>>());

    for (int i = 0; i < m; i++) {
        int u, v;
        double w;
        f >> u >> v >> w;
        graph[u].push_back({w, v});
        graph[v].push_back({w, u});
    }
    f.close();
}