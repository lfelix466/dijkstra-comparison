#include <iostream>
#include <fstream>
#include <vector>
#include <deque>
#include <string>
#include <limits>
#include <numeric>
#include <chrono>
#include <filesystem>
#include <cmath>
#include <algorithm>

using namespace std;
namespace fs = std::filesystem;

const int INF = numeric_limits<int>::max();

// Funções para os caminhos dos arquivos
string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

string get_input_file_alt(int x) {
    fs::create_directories("input");
    string num = (x < 10 ? "0" : "") + to_string(x);
    return "input/arq" + num + ".in";
}

// Função de leitura de grafo com fallback e conversão de peso para int
void create_graph_converted(int x, int &n, int &m, int &s, int &d,
                            vector<vector<pair<int, int>>> &graph, int &max_weight) {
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
    graph.assign(n, vector<pair<int, int>>());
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

// Relaxamento para o Dial Bidirectional
bool relax_dial(
    vector<int>& dist_A,
    vector<deque<int>>& buckets_A,
    const vector<int>& dist_B,
    size_t& idx_A,
    int& min_dist,
    const vector<vector<pair<int, int>>>& graph,
    int max_weight) {
    
    while (idx_A < buckets_A.size() && buckets_A[idx_A].empty()) {
        idx_A++;
    }
    if (idx_A >= buckets_A.size()) return false;

    int u = buckets_A[idx_A].front();
    buckets_A[idx_A].pop_front();

    for (const auto& edge : graph[u]) {
        int weight = edge.first;
        int v = edge.second;

        int new_dist = dist_A[u] + weight;
        if (new_dist < dist_A[v]) {
            if (dist_A[v] != INF) {
                int old_bucket = dist_A[v] % (max_weight + 1);
                auto it = find(buckets_A[old_bucket].begin(), buckets_A[old_bucket].end(), v);
                if (it != buckets_A[old_bucket].end()) {
                    buckets_A[old_bucket].erase(it);
                }
            }
            dist_A[v] = new_dist;
            int new_bucket = new_dist % (max_weight + 1);
            buckets_A[new_bucket].push_back(v);

            if (dist_B[v] != INF) {
                int total_dist = dist_A[v] + dist_B[v];
                if (total_dist < min_dist) min_dist = total_dist;
            }
        }
    }
    return true;
}

// Bidirectional Dial Dijkstra
int bidirectional_dijkstra_dial(int n, int source, int dest,
                                 const vector<vector<pair<int, int>>> &graph,
                                 int max_weight) {
    if (source == dest) return 0;

    vector<int> dist_f(n, INF);
    vector<deque<int>> buckets_f(max_weight + 1);
    dist_f[source] = 0;
    buckets_f[0].push_back(source);

    vector<int> dist_b(n, INF);
    vector<deque<int>> buckets_b(max_weight + 1);
    dist_b[dest] = 0;
    buckets_b[0].push_back(dest);

    int min_dist = INF;
    size_t idx_f = 0, idx_b = 0;

    while (min_dist > static_cast<int>(idx_f + idx_b)) {
        if (idx_f <= idx_b) {
            if (!relax_dial(dist_f, buckets_f, dist_b, idx_f, min_dist, graph, max_weight)) break;
        } else {
            if (!relax_dial(dist_b, buckets_b, dist_f, idx_b, min_dist, graph, max_weight)) break;
        }
    }

    return min_dist;
}

// Função principal
int main() {
    vector<long long> tempos_ns;
    int n, m, s, d, max_weight;
    vector<vector<pair<int,int>>> graph_int;

    // Lê arquivo (tenta graph_X.txt e arqXX.in)
    create_graph_converted(10, n, m, s, d, graph_int, max_weight);

    const int iterations = 100;
    cout << "Bidirectional Dial Dijkstra benchmark:\n";

    for (int i = 0; i < iterations; i++) {
        auto start = chrono::high_resolution_clock::now();
        int dist = bidirectional_dijkstra_dial(n, s, d, graph_int, max_weight);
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
    for (auto t : tempos_ns) variance += (t - avg_time) * (t - avg_time);
    variance /= tempos_ns.size();
    double std_dev = sqrt(variance);

    cout << "Media: " << avg_time << " ns\n";
    cout << "Mediana: " << median_time << " ns\n";
    cout << "Desvio padrao: " << std_dev << " ns\n";
    cout << "Minimo: " << min_time << " ns\n";
    cout << "Maximo: " << max_time << " ns\n";

    return 0;
}
