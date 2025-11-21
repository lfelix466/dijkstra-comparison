#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <filesystem>
#include <cmath>

using namespace std;
namespace fs = std::filesystem;

const double INF = numeric_limits<double>::infinity();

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
                            vector<vector<pair<double, int>>> &graph)
{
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

// ===============================================================
//  DIJKSTRA BIDIRECIONAL
// ===============================================================

bool relax_dijkstra(
    vector<double>& dist_A, 
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_A, 
    const vector<double>& dist_B, 
    double& min_dist, 
    const vector<vector<pair<double, int>>>& graph) 
{
    if (heap_A.empty()) return false;

    auto [du, u] = heap_A.top();
    heap_A.pop();

    if (du > dist_A[u]) return true;

    for (auto [w, v] : graph[u]) {
        double nd = du + w;

        if (nd < dist_A[v]) {
            dist_A[v] = nd;
            heap_A.push({nd, v});
        }

        if (dist_B[v] != INF) {
            double candidate = nd + dist_B[v];
            if (candidate < min_dist)
                min_dist = candidate;
        }
    }

    return true;
}

double dijkstra_bidirectional(int n, int source, int dest,
                              const vector<vector<pair<double, int>>> &graph) 
{
    if (source == dest) return 0.0;

    vector<double> dist_f(n, INF), dist_b(n, INF);

    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> heap_f, heap_b;
    dist_f[source] = 0;
    dist_b[dest] = 0;
    heap_f.push({0, source});
    heap_b.push({0, dest});

    double min_dist = INF;

    while (!heap_f.empty() && !heap_b.empty()) {
        if (min_dist <= heap_f.top().first + heap_b.top().first)
            break;

        if (heap_f.top().first < heap_b.top().first) {
            if (!relax_dijkstra(dist_f, heap_f, dist_b, min_dist, graph)) break;
        } else {
            if (!relax_dijkstra(dist_b, heap_b, dist_f, min_dist, graph)) break;
        }
    }

    return min_dist;
}

// =====
// MAIN
// =====

void EscoheIntervalo(int inicio, int fim){
    int n, m, s, d;
    vector<vector<pair<double, int>>> graph;

    for(int i = inicio; i <= fim; i++){
        create_graph_converted(i, n, m, s, d, graph);
        double dist = dijkstra_bidirectional(n, s, d, graph);
        if(floor(dist) == dist) {
            cout << (int)dist << endl;
        } else {
            cout << fixed << setprecision(3) << dist << endl;
        }
    }
}

int main() {

    EscoheIntervalo(1, 10); //Escolha o intervalo dos arquivos. Ex: arq01 ate arq10 
    
    return 0;
}
