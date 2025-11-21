#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <cmath>
#include <limits>
#include <chrono>
#include <numeric>
#include <filesystem>
#include <string>

using namespace std;
namespace fs = std::filesystem;

// =====================
//  ARQUIVOS DE ENTRADA
// =====================

// Caminho padrão: graph_X.txt
string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

// Caminho alternativo: arqXX.in  (ex.: arq01.in, arq10.in)
string get_input_file_alt(int x) {
    fs::create_directories("input");

    // zero à esquerda até 2 dígitos
    string num = (x < 10 ? "0" : "") + to_string(x);

    return "input/arq" + num + ".in";
}

// ==========================
// LEITURA COM O MESMO PADRÃO
// ==========================

void create_graph_converted(int x, int &n, int &m, int &s, int &d,
                            vector<vector<pair<int, int>>> &graph,
                            int &max_weight) 
{
    string file = get_input_file(x);
    ifstream f(file);

    // tenta arquivo alternativo se o padrão não existir
    if (!f.is_open()) {
        string alt_file = get_input_file_alt(x);
        f.open(alt_file);

        if (!f.is_open()) {
            cerr << "Erro ao abrir arquivos: " << file 
                 << " e " << alt_file << endl;
            exit(1);
        } else {
            cout << "Lendo arquivo alternativo: " << alt_file << endl;
        }
    } else {
        cout << "Lendo arquivo: " << file << endl;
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

// ==============
// DIAL'S DIJKSTRA
// ==============

double dijkstra_dial(int n, int source, int dest,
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

int main() {
    vector<long long> tempos_ns;
    int n, m, s, d, max_weight;
    vector<vector<pair<int, int>>> graph;

    // mesmo padrão do primeiro código
    create_graph_converted(10, n, m, s, d, graph, max_weight);

    const int iterations = 100;
    cout << "Dial's Dijkstra benchmark:\n";

    for (int i = 0; i < iterations; i++) {
        auto start = chrono::high_resolution_clock::now();
        double dist = dijkstra_dial(n, s, d, graph, max_weight);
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

    cout << "Média: " << avg_time << " ns\n";
    cout << "Mediana: " << median_time << " ns\n";
    cout << "Desvio padrão: " << std_dev << " ns\n";
    cout << "Mínimo: " << min_time << " ns\n";
    cout << "Máximo: " << max_time << " ns\n";

    return 0;
}
