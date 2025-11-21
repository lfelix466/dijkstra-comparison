#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <string>
#include <limits>
#include <filesystem>
#include <numeric>
#include <chrono>
#include <cmath>

using namespace std;
namespace fs = std::filesystem;

// Caminho padrão: graph_X.txt
string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

// Caminho alternativo: arqXX.in  (ex.: arq01.in, arq10.in)
string get_input_file_alt(int x) {
    fs::create_directories("input");

    // Se quiser manter zero à esquerda até 2 dígitos:
    string num = (x < 10 ? "0" : "") + to_string(x);

    return "input/arq" + num + ".in";
}

// Lê o grafo de graph_X.txt OU arqXX.in
void create_graph(int x, int &n, int &m, int &s, int &d, vector<vector<pair<double,int>>> &graph) {
    string file = get_input_file(x);
    ifstream f(file);

    // Se arquivo graph_X.txt não existir, tenta arqXX.in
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

double dijkstra(int n, int source, int dest, const vector<vector<pair<double,int>>> &graph) {
    const double INF = numeric_limits<double>::infinity();

    vector<double> dist(n, INF);
    vector<int> parent(n, -1);
    dist[source] = 0.0;

    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
    pq.push({0.0, source});

    while (!pq.empty()) {
        auto [du, u] = pq.top();
        pq.pop();

        if (du > dist[u]) continue;

        for (auto [w, v] : graph[u]) {
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    return dist[dest];
}

int main() {
    vector<long long> tempos_ns;
    int n, m, s, d;
    vector<vector<pair<double,int>>> graph;

    // Aqui você escolhe qual arquivo quer ler (1 → graph_1.txt ou arq01.in)
    create_graph(10, n, m, s, d, graph);

    const int iterations = 100;
    cout << "Standard Dijkstra benchmark:\n";

    for (int i = 0; i < iterations; i++) {
        auto start = chrono::high_resolution_clock::now();
        double dist = dijkstra(n, s, d, graph);
        auto end = chrono::high_resolution_clock::now();

        auto duration_ns = chrono::duration_cast<chrono::nanoseconds>(end - start);
        tempos_ns.push_back(duration_ns.count());

        cout << "Iter " << i + 1 << ": dist=" << dist
             << " time=" << duration_ns.count() << " ns\n";
    }

    long long min_time = *min_element(tempos_ns.begin(), tempos_ns.end());
    long long max_time = *max_element(tempos_ns.begin(), tempos_ns.end());
    double avg_time = accumulate(tempos_ns.begin(), tempos_ns.end(), 0.0) / tempos_ns.size();

    vector<long long> sorted_times = tempos_ns;
    sort(sorted_times.begin(), sorted_times.end());

    long double median_time;
    int mid = sorted_times.size() / 2;
    if (sorted_times.size() % 2 == 0) {
        median_time = (static_cast<long double>(sorted_times[mid - 1]) +
                       static_cast<long double>(sorted_times[mid])) / 2.0L;
    } else {
        median_time = static_cast<long double>(sorted_times[mid]);
    }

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
