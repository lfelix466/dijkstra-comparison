#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <numeric>
#include <chrono>
#include <filesystem>
#include <algorithm>
#include <cmath>

using namespace std;
namespace fs = std::filesystem;

const double INF = numeric_limits<double>::infinity();

// =====================
//  ARQUIVOS DE ENTRADA
// =====================

// Caminho padrão: graph_X.txt
string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

// Caminho alternativo: arqXX.in
string get_input_file_alt(int x) {
    fs::create_directories("input");
    string num = (x < 10 ? "0" : "") + to_string(x);
    return "input/arq" + num + ".in";
}

// ==========================
// LEITURA COM O MESMO PADRÃO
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
        } else {
            cout << "Lendo arquivo alternativo: " << alt_file << endl;
        }
    } else {
        cout << "Lendo arquivo: " << file << endl;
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
//  DIJKSTRA BIDIRECIONAL (seu algoritmo original - mantém igual)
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

int main() {
    vector<long long> tempos_ns;
    int n, m, s, d;
    vector<vector<pair<double, int>>> graph;

    // agora usa a MESMA lógica do outro código!
    create_graph_converted(10, n, m, s, d, graph);

    const int iterations = 100;
    cout << "Bidirectional Dijkstra benchmark:\n";

    for (int i = 0; i < iterations; i++) {
        auto start = chrono::high_resolution_clock::now();
        double dist = dijkstra_bidirectional(n, s, d, graph);
        auto end = chrono::high_resolution_clock::now();

        auto duration_ns = chrono::duration_cast<chrono::nanoseconds>(end - start);
        tempos_ns.push_back(duration_ns.count());

        cout << "Iter " << i+1 << ": dist=" << dist
             << " time=" << duration_ns.count() << " ns\n";
    }

    long long min_time = *min_element(tempos_ns.begin(), tempos_ns.end());
    long long max_time = *max_element(tempos_ns.begin(), tempos_ns.end());
    double avg_time = accumulate(tempos_ns.begin(), tempos_ns.end(), 0.0) / tempos_ns.size();

    vector<long long> sorted_times = tempos_ns;
    sort(sorted_times.begin(), sorted_times.end());
    
    long double median_time;
    size_t mid = sorted_times.size() / 2;

    if (sorted_times.size() % 2 == 0) {
        median_time = (static_cast<long double>(sorted_times[mid - 1]) +
        static_cast<long double>(sorted_times[mid])) / 2.0L;
    } else {
        median_time = static_cast<long double>(sorted_times[mid]);
    }

    double variance = 0.0;
    for (auto t : tempos_ns)
        variance += (t - avg_time) * (t - avg_time);

    variance /= tempos_ns.size();
    double std_dev = sqrt(variance);

    cout << "Media: " << avg_time << " ns\n";
    cout << "Mediana: " << median_time << " ns\n";
    cout << "Desvio padrao: " << std_dev << " ns\n";
    cout << "Minimo: " << min_time << " ns\n";
    cout << "Maximo: " << max_time << " ns\n";

    return 0;
}
