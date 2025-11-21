#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <cmath>
#include <limits>
#include <filesystem>
#include <string>

using namespace std;
namespace fs = std::filesystem;

// =====================
//  ARQUIVOS DE ENTRADA
// =====================

string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

string get_input_file_alt(int x) {
    fs::create_directories("input");
    string num = (x < 10 ? "0" : "") + to_string(x);
    return "input/arq" + num + ".in";
}

// ==========================
// LEITURA DO GRAFO
// ==========================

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

// ==========================
// DIAL'S DIJKSTRA
// ==========================

int dijkstra_dial(int n, int source, int dest,
                  const vector<vector<pair<int, int>>> &graph,
                  int max_weight)
{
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

// =====
// MAIN
// =====

void EscoheIntervalo(int inicio, int fim){
    int n, m, s, d, max_weight;
    vector<vector<pair<int, int>>> graph;

    for(int i = inicio; i <= fim; i++){
        create_graph_converted(i, n, m, s, d, graph, max_weight);
        int dist = dijkstra_dial(n, s, d, graph, max_weight);
        cout << dist << endl;
    }
}

int main() {

    EscoheIntervalo(1, 10); //Escolha o intervalo dos arquivos. Ex: arq01 ate arq10 
    
    return 0;
}
