#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <limits>
#include <filesystem>
#include <numeric>
#include <chrono>
#include <cmath>
#include <algorithm>
#include <iomanip>
#include "gurobi_c++.h"

using namespace std;
namespace fs = std::filesystem;

// Caminhos de arquivos (original e alternativo)
string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

string get_input_file_alt(int x) {
    fs::create_directories("input");
    string num = (x < 10 ? "0" : "") + to_string(x);
    return "input/arq" + num + ".in";
}

// Estrutura para armazenar as arestas direcionadas
struct Edge {
    int u, v;
    double weight;
};

// Função de leitura com fallback para PL
void read_edges_lp(int x, int &n, size_t &m_dir, int &s, int &d, vector<Edge> &edges) {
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

    int m_orig;
    f >> n >> m_orig >> s >> d;
    edges.clear();

    for (int i = 0; i < m_orig; i++) {
        int u, v;
        double w;
        f >> u >> v >> w;

        // Duas arestas direcionadas para cada aresta não-direcionada
        edges.push_back({u, v, w});
        edges.push_back({v, u, w});
    }

    f.close();
    m_dir = edges.size(); // 2 * M_orig
}

// Função LP para caminho mínimo
double shortest_path_lp(int n, size_t m_dir, int source, int dest, const vector<Edge> &edges) {
    try {
        GRBEnv env = GRBEnv();
        GRBModel model = GRBModel(env);
        model.set(GRB_IntParam_OutputFlag, 0); // desativa output do Gurobi

        vector<GRBVar> x_vars(m_dir);
        for (int i = 0; i < m_dir; i++) {
            x_vars[i] = model.addVar(0.0, 1.0, 0.0, GRB_CONTINUOUS,
                                     "x_" + to_string(edges[i].u) + "_" + to_string(edges[i].v) + "_" + to_string(i));
        }

        GRBLinExpr objective = 0;
        for (int i = 0; i < m_dir; i++) {
            objective += edges[i].weight * x_vars[i];
        }
        model.setObjective(objective, GRB_MINIMIZE);

        // Restrições de conservação de fluxo
        for (int node = 0; node < n; node++) {
            GRBLinExpr flow_balance = 0;
            for (int i = 0; i < m_dir; i++) {
                if (edges[i].u == node) flow_balance -= x_vars[i];
                if (edges[i].v == node) flow_balance += x_vars[i];
            }

            if (node == source)
                model.addConstr(flow_balance == -1, "source_" + to_string(node));
            else if (node == dest)
                model.addConstr(flow_balance == 1, "dest_" + to_string(node));
            else
                model.addConstr(flow_balance == 0, "node_" + to_string(node));
        }

        model.optimize();

        if (model.get(GRB_IntAttr_Status) == GRB_OPTIMAL)
            return model.get(GRB_DoubleAttr_ObjVal);
        else if (model.get(GRB_IntAttr_Status) == GRB_INF_OR_UNBD) {
            cerr << "Modelo inviável ou não limitado." << endl;
            return -1.0;
        } else {
            cerr << "Modelo não encontrou solução ótima. Status: " 
                 << model.get(GRB_IntAttr_Status) << endl;
            return -1.0;
        }

    } catch (GRBException e) {
        cerr << "Erro Gurobi: " << e.getMessage() << endl;
        return -1.0;
    } catch (...) {
        cerr << "Erro desconhecido durante otimização." << endl;
        return -1.0;
    }
}

int main() {
    vector<long long> tempos_ns;
    vector<double> distances;
    int n, s, d;
    size_t m_dir;
    vector<Edge> edges;

    // Leitura com fallback
    read_edges_lp(10, n, m_dir, s, d, edges);

    const int iterations = 10;
    cout << "Linear Programming Shortest Path benchmark:\n";
    cout << "N = " << n << ", M_dir = " << m_dir << ", S = " << s << ", D = " << d << endl;

    for (int i = 0; i < iterations; i++) {
        auto start = chrono::high_resolution_clock::now();
        double dist = shortest_path_lp(n, m_dir, s, d, edges);
        auto end = chrono::high_resolution_clock::now();

        auto duration_ns = chrono::duration_cast<chrono::nanoseconds>(end - start);
        tempos_ns.push_back(duration_ns.count());
        distances.push_back(dist);

        cout << "Iter " << i+1 << ": dist=" << fixed << setprecision(3) << dist
             << " time=" << duration_ns.count() << " ns ("
             << duration_ns.count() / 1e6 << " ms)\n";
    }

    long long min_time = *min_element(tempos_ns.begin(), tempos_ns.end());
    long long max_time = *max_element(tempos_ns.begin(), tempos_ns.end());
    double avg_time = accumulate(tempos_ns.begin(), tempos_ns.end(), 0.0) / tempos_ns.size();

    vector<long long> sorted_times = tempos_ns;
    sort(sorted_times.begin(), sorted_times.end());
    long double median_time;
    size_t mid = sorted_times.size() / 2;
    if (sorted_times.size() % 2 == 0)
        median_time = (static_cast<long double>(sorted_times[mid - 1]) +
                       static_cast<long double>(sorted_times[mid])) / 2.0L;
    else
        median_time = static_cast<long double>(sorted_times[mid]);

    double variance = 0.0;
    for (auto t : tempos_ns) variance += (t - avg_time) * (t - avg_time);
    variance /= tempos_ns.size();
    double std_dev = sqrt(variance);

    double avg_dist = accumulate(distances.begin(), distances.end(), 0.0) / distances.size();
    double min_dist = *min_element(distances.begin(), distances.end());
    double max_dist = *max_element(distances.begin(), distances.end());

    cout << "\n=== ESTATÍSTICAS DE TEMPO ===\n";
    cout << "Média: " << avg_time << " ns (" << avg_time / 1e6 << " ms)\n";
    cout << "Mediana: " << median_time << " ns (" << median_time / 1e6 << " ms)\n";
    cout << "Desvio padrão: " << std_dev << " ns (" << std_dev / 1e6 << " ms)\n";
    cout << "Mínimo: " << min_time << " ns (" << min_time / 1e6 << " ms)\n";
    cout << "Máximo: " << max_time << " ns (" << max_time / 1e6 << " ms)\n";

    cout << "\n=== ESTATÍSTICAS DE DISTÂNCIA ===\n";
    cout << "Distância média: " << fixed << setprecision(3) << avg_dist << "\n";
    cout << "Distância mínima: " << fixed << setprecision(3) << min_dist << "\n";
    cout << "Distância máxima: " << fixed << setprecision(3) << max_dist << "\n";

    return 0;
}
