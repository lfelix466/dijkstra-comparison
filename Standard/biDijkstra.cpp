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

using namespace std;
namespace fs = std::filesystem;

const double INF = numeric_limits<double>::infinity();

// Função para criar o caminho do arquivo
string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

// Função para ler o grafo
void create_graph(int x, int &n, int &m, int &s, int &d,
                  vector<vector<pair<double, int>>> &graph) {
    string file = get_input_file(x);
    ifstream f(file);
    if (!f.is_open()) {
        cerr << "Erro ao abrir arquivo " << file << endl;
        exit(1);
    }

    f >> n >> m >> s >> d;
    graph.assign(n, vector<pair<double, int>>());

    for (int i = 0; i < m; i++) {
        int u, v;
        double w; 
        f >> u >> v >> w;
        graph[u].push_back({w, v});
        graph[v].push_back({w, u});
    }
    f.close();
}

bool relax_dijkstra(
    vector<double>& dist_A, 
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_A, 
    const vector<double>& dist_B, 
    const priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>>& heap_B,
    double& min_dist, 
    const vector<vector<pair<double, int>>>& graph) {
    if (heap_A.empty()) return false;

    auto [du, u] = heap_A.top();
    heap_A.pop();

    // Se já encontramos um caminho menor, podemos parar
    if (du > dist_A[u]) return true;

    // Relaxa vizinhos
    for (auto [w, v] : graph[u]) {
        double nd = du + w;
        if (nd < dist_A[v]) {
            dist_A[v] = nd;
            heap_A.push({nd, v});
        }

        // Se o outro lado já visitou v, verificamos caminho completo
        if (dist_B[v] != INF) {
            double candidate = nd + dist_B[v];
            if (candidate < min_dist) {
                min_dist = candidate;
            }
        }
    }

    return true;
}

double dijkstra_bidirectional(int n, int source, int dest,
                              const vector<vector<pair<double, int>>> &graph) {
    if (source == dest) return 0.0;
    
    // Estruturas para busca a partir do source
    vector<double> dist_f(n, INF);
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> heap_f;
    dist_f[source] = 0.0;
    heap_f.push({0.0, source});
    
    // Estruturas para a busca a partir do destination
    vector<double> dist_b(n, INF);
    priority_queue<pair<double, int>, vector<pair<double, int>>, greater<>> heap_b;
    dist_b[dest] = 0.0;
    heap_b.push({0.0, dest});

    double min_dist = INF; 
    
    while (!heap_f.empty() && !heap_b.empty()) {
        if (min_dist <= heap_f.top().first + heap_b.top().first) {
            break; 
        }
        
        // relaxar heap com melhor prioridade
        if (heap_f.top().first < heap_b.top().first) {
             if (!relax_dijkstra(dist_f, heap_f, dist_b, heap_b, min_dist, graph)) break;
        } else {
             if (!relax_dijkstra(dist_b, heap_b, dist_f, heap_f, min_dist, graph)) break;
        }
    }

    return min_dist;
}

int main() {
    vector<long long> tempos_ns;  // armazenar tempos em nanosegundos
    int n, m, s, d;
    vector<vector<pair<double, int>>> graph;
    create_graph(1, n, m, s, d, graph);

    const int iterations = 100; // número de iterações para média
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