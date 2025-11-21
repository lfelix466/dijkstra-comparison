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
#include "gurobi_c++.h"

using namespace std;
namespace fs = std::filesystem;

// Função para criar o caminho do arquivo (mantida)
string get_input_file(int x) {
    fs::create_directories("input");
    return "input/graph_" + to_string(x) + ".txt";
}

// Estrutura para armazenar as arestas direcionadas
struct Edge {
    int u, v;
    double weight;
};

// Função CORRIGIDA para ler as arestas e criar o par direcionado (para PL)
// Ela lê M arestas não-direcionadas do arquivo, mas popula o vetor 'edges' com 2M arestas direcionadas.
void read_edges_lp(int x, int &n, int &m_dir, int &s, int &d, vector<Edge> &edges) {
    string file = get_input_file(x);
    ifstream f(file);
    if (!f.is_open()) {
        cerr << "Erro ao abrir arquivo " << file << endl;
        exit(1);
    }

    int m_orig;
    f >> n >> m_orig >> s >> d;
    edges.clear(); // Limpa o vetor

    // Itera sobre o número original de arestas (M_orig)
    for (int i = 0; i < m_orig; i++) {
        int u, v;
        double w;
        f >> u >> v >> w;
        
        // 1. Aresta direcionada u -> v
        edges.push_back({u, v, w});
        
        // 2. Aresta direcionada v -> u (devido à bidirecionalidade)
        edges.push_back({v, u, w});
    }
    f.close();
    
    // m_dir é o número total de arestas direcionadas (2 * M_orig)
    m_dir = edges.size();
}


double shortest_path_lp(int n, int m_dir, int source, int dest, const vector<Edge> &edges) {
    // m_dir agora é 2 * M_original, o número de variáveis.
    try {
        // Criar ambiente Gurobi
        GRBEnv env = GRBEnv();
        GRBModel model = GRBModel(env);
        
        // Desabilitar output do Gurobi para benchmarking
        model.set(GRB_IntParam_OutputFlag, 0);
        
        // Variáveis de decisão: x_e para cada aresta e (variáveis contínuas entre 0 e 1)
        // O tamanho deve ser m_dir (o dobro do original)
        vector<GRBVar> x_vars(m_dir);
        for (int i = 0; i < m_dir; i++) {
            // Arestas de fluxo: 0 <= x_i <= 1
            x_vars[i] = model.addVar(0.0, 1.0, 0.0, GRB_CONTINUOUS, 
                                     "x_" + to_string(edges[i].u) + "_" + to_string(edges[i].v) + "_" + to_string(i));
        }
        
        // Função objetivo: minimizar a soma dos pesos das arestas selecionadas
        GRBLinExpr objective = 0;
        for (int i = 0; i < m_dir; i++) {
            objective += edges[i].weight * x_vars[i];
        }
        model.setObjective(objective, GRB_MINIMIZE);
        
        // Restrições de conservação de fluxo para cada nó
        for (int node = 0; node < n; node++) {
            GRBLinExpr flow_balance = 0;
            
            // Para cada aresta direcionada, verificar se está conectada ao nó atual
            for (int i = 0; i < m_dir; i++) {
                // Se a aresta sai de 'node' (u -> v), fluxo SAINDO (negativo)
                if (edges[i].u == node) {
                    flow_balance -= x_vars[i];
                }
                // Se a aresta entra em 'node' (v -> u), fluxo ENTRANDO (positivo)
                if (edges[i].v == node) {
                    flow_balance += x_vars[i];
                }
            }
            
            // Aplicar restrição baseada no tipo de nó
            if (node == source) {
                // Nó origem: fluxo líquido = -1
                model.addConstr(flow_balance == -1, "source_" + to_string(node));
            } else if (node == dest) {
                // Nó destino: fluxo líquido = 1
                model.addConstr(flow_balance == 1, "dest_" + to_string(node));
            } else {
                // Nós intermediários: fluxo líquido = 0
                model.addConstr(flow_balance == 0, "node_" + to_string(node));
            }
        }
        
        // Otimizar o modelo
        model.optimize();
        
        // Verificar se a solução é ótima
        if (model.get(GRB_IntAttr_Status) == GRB_OPTIMAL) {
            double objective_value = model.get(GRB_DoubleAttr_ObjVal);
            
            // A solução deve ser inteira devido à unimodularidade da matriz
            // (A verificação de integridade não é crítica, mas é boa prática para entender a teoria)
            // bool integer_solution = true; 
            // ... (código de verificação omitido por brevidade, mas o valor objetivo é o que importa)
            
            return objective_value;
        } else if (model.get(GRB_IntAttr_Status) == GRB_INF_OR_UNBD) {
            cerr << "O modelo é inviável ou não limitado." << endl;
            return -1.0;
        } else {
            cerr << "O modelo não encontrou uma solução ótima. Status: " << model.get(GRB_IntAttr_Status) << endl;
            return -1.0;
        }
        
    } catch (GRBException e) {
        cerr << "Erro do Gurobi: " << e.getMessage() << endl;
        return -1.0;
    } catch (...) {
        cerr << "Erro desconhecido durante a otimização." << endl;
        return -1.0;
    }
}

int main() {
    vector<long long> tempos_ns;  // armazenar tempos em nanosegundos
    int n, m_dir, s, d;
    vector<Edge> edges;
    
    // Corrigido: Usar a função de leitura para PL
    read_edges_lp(1, n, m_dir, s, d, edges);

    const int iterations = 10;
    vector<double> distances;
    
    cout << "Linear Programming Shortest Path benchmark (CORRIGIDO):\n";
    cout << "N = " << n << ", M_dir = " << m_dir << ", S = " << s << ", D = " << d << endl;

    // Estatísticas (o resto do main é mantido, mas com a variável m_dir)
    for (int i = 0; i < iterations; i++) {
        auto start = chrono::high_resolution_clock::now();
        // Passa o número correto de variáveis (m_dir) para a função LP
        double dist = shortest_path_lp(n, m_dir, s, d, edges);
        auto end = chrono::high_resolution_clock::now();

        auto duration_ns = chrono::duration_cast<chrono::nanoseconds>(end - start);
        tempos_ns.push_back(duration_ns.count());
        distances.push_back(dist);

        cout << "Iter " << i+1 << ": dist=" << fixed << setprecision(3) << dist
             << " time=" << duration_ns.count() << " ns ("
             << duration_ns.count() / 1e6 << " ms)\n";
    }

    // Estatísticas de tempo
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

    // Estatísticas de distância
    double avg_dist = accumulate(distances.begin(), distances.end(), 0.0) / distances.size();
    double min_dist = *min_element(distances.begin(), distances.end());
    double max_dist = *max_element(distances.begin(), distances.end());

    cout << "\n=== ESTATÍSTICAS DE TEMPO ===" << endl;
    cout << "Média: " << avg_time << " ns (" << avg_time / 1e6 << " ms)" << endl;
    cout << "Mediana: " << median_time << " ns (" << median_time / 1e6 << " ms)" << endl;
    cout << "Desvio padrão: " << std_dev << " ns (" << std_dev / 1e6 << " ms)" << endl;
    cout << "Mínimo: " << min_time << " ns (" << min_time / 1e6 << " ms)" << endl;
    cout << "Máximo: " << max_time << " ns (" << max_time / 1e6 << " ms)" << endl;
    
    cout << "\n=== ESTATÍSTICAS DE DISTÂNCIA ===" << endl;
    cout << "Distância média: " << fixed << setprecision(3) << avg_dist << endl;
    cout << "Distância mínima: " << fixed << setprecision(3) << min_dist << endl;
    cout << "Distância máxima: " << fixed << setprecision(3) << max_dist << endl;

    return 0;
}