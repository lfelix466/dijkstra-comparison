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

string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

void create_graph_converted(int x, int &n, int &m, int &s, int &d,
                            vector<vector<pair<int, int>>> &graph, int &max_weight) {
    string file = get_input_file(x);
    ifstream f(file);
    if (!f) {
        cerr << "Erro ao abrir arquivo: " << file << endl;
        exit(1);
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

bool relax_dial(
    vector<int>& dist_A,
    vector<deque<int>>& buckets_A,
    const vector<int>& dist_B,
    size_t& idx_A,
    int& min_dist,
    const vector<vector<pair<int, int>>>& graph,
    int max_weight) {
    
    // Encontra o próximo balde não vazio
    while (idx_A < buckets_A.size() && buckets_A[idx_A].empty()) {
        idx_A++;
    }
    
    // Se não há mais vértices para processar
    if (idx_A >= buckets_A.size()) {
        return false;
    }
    
    // Remove o vértice do balde atual
    int u = buckets_A[idx_A].front();
    buckets_A[idx_A].pop_front();
    
    // Para cada vizinho do vértice u
    for (const auto& edge : graph[u]) {
        int weight = edge.first;
        int v = edge.second;
        
        // Relaxamento da aresta
        int new_dist = dist_A[u] + weight;
        
        if (new_dist < dist_A[v]) {
            // Remove v do balde antigo se já estava em algum
            if (dist_A[v] != INF) {
                int old_bucket = dist_A[v] % (max_weight + 1);
                auto it = find(buckets_A[old_bucket].begin(), buckets_A[old_bucket].end(), v);
                if (it != buckets_A[old_bucket].end()) {
                    buckets_A[old_bucket].erase(it);
                }
            }
            
            // Atualiza a distância e adiciona ao novo balde
            dist_A[v] = new_dist;
            int new_bucket = new_dist % (max_weight + 1);
            buckets_A[new_bucket].push_back(v);
            
            // Atualiza a menor distância se encontrou interseção
            if (dist_B[v] != INF) {
                int total_dist = dist_A[v] + dist_B[v];
                if (total_dist < min_dist) {
                    min_dist = total_dist;
                }
            }
        }
    }
    
    return true;
}

int bidirectional_dijkstra_dial(int n, int source, int dest,
                                 const vector<vector<pair<int, int>>> &graph,
                                 int max_weight) {
    if (source == dest) return 0;

    // Estruturas para busca a partir do source
    vector<int> dist_f(n, INF);
    vector<deque<int>> buckets_f(max_weight + 1); 
    dist_f[source] = 0;
    buckets_f[0].push_back(source);

    // Estruturas para a busca a partir do destination
    vector<int> dist_b(n, INF);
    vector<deque<int>> buckets_b(max_weight + 1); 
    dist_b[dest] = 0;
    buckets_b[0].push_back(dest);
    
    int min_dist = INF; 
    size_t idx_f = 0;
    size_t idx_b = 0;

    // Alterna as buscas. O algoritmo para quando min_dist <= idx_f + idx_b.
    while (min_dist > static_cast<int>(idx_f + idx_b)) {
        
        // Expande a busca que está na menor fronteira
        if (idx_f <= idx_b) {
            if (!relax_dial(dist_f, buckets_f, dist_b, idx_f, min_dist, graph, max_weight)) break;
        } else {
            if (!relax_dial(dist_b, buckets_b, dist_f, idx_b, min_dist, graph, max_weight)) break;
        }
    }

    return min_dist;
}

#include <algorithm>
#include <cmath>
#include <numeric>
#include <vector>
#include <iostream>
#include <chrono>
using namespace std;

int main() {
    vector<long long> tempos_ns;  // armazenar tempos em nanosegundos
    int n, m, s, d, max_weight;
    vector<vector<pair<int,int>>> graph_int;
    create_graph_converted(1, n, m, s, d, graph_int, max_weight);

    const int iterations = 100; // número de iterações para média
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

    // Estatísticas: média, mínima, máxima
    long long min_time = *min_element(tempos_ns.begin(), tempos_ns.end());
    long long max_time = *max_element(tempos_ns.begin(), tempos_ns.end());
    double avg_time = accumulate(tempos_ns.begin(), tempos_ns.end(), 0.0) / tempos_ns.size();

    // Mediana
    vector<long long> sorted_times = tempos_ns;
    sort(sorted_times.begin(), sorted_times.end());
    long double median_time;
    int mid = sorted_times.size() / 2;
    if (sorted_times.size() % 2 == 0) {
        median_time = (static_cast<long double>(sorted_times[mid - 1]) + static_cast<long double>(sorted_times[mid])) / 2.0L;
    } else {
        median_time = static_cast<long double>(sorted_times[mid]);
    }

    // Desvio padrão
    double variance = 0.0;
    for (auto t : tempos_ns) {
        variance += (t - avg_time) * (t - avg_time);
    }
    variance /= tempos_ns.size();
    double std_dev = sqrt(variance);

    cout << "Média: " << avg_time << " ns\n";
    cout << "Mediana: " << median_time << " ns\n";
    cout << "Desvio padrão: " << std_dev << " ns\n";
    cout << "Mínimo: " << min_time << " ns\n";
    cout << "Máximo: " << max_time << " ns\n";

    return 0;
}

