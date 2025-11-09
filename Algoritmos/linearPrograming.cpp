#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <numeric>
#include <chrono>
#include "ortools/linear_solver/linear_solver.h"

using namespace std;
using namespace operations_research;

string get_input_file(int x) {
    return "input/graph_" + to_string(x) + ".txt";
}

void create_graph(int x, int &n, int &m, int &s, int &d, vector<vector<pair<double,int>>> &graph) {
    string file = get_input_file(x);
    ifstream f(file);
    if (!f.is_open()) { cerr << "Erro ao abrir arquivo " << file << endl; exit(1); }
    f >> n >> m >> s >> d;
    graph.assign(n, vector<pair<double,int>>());
    for (int i = 0; i < m; i++) {
        int u, v; double w;
        f >> u >> v >> w;
        graph[u].push_back({w, v});
        graph[v].push_back({w, u});
    }
    f.close();
}

double shortest_path_lp(int n, int s, int d, const vector<vector<pair<double,int>>> &graph) {
    // Cria solver LP
    MPSolver solver("ShortestPath", MPSolver::GLOP_LINEAR_PROGRAMMING);

    // Variáveis x_{u,v} (usando mapa)
    vector<vector<MPVariable*>> x(n, vector<MPVariable*>(n, nullptr));
    for (int u = 0; u < n; u++) {
        for (auto [w, v] : graph[u]) {
            if (!x[u][v]) {
                x[u][v] = solver.MakeNumVar(0.0, 1.0, "");
                x[v][u] = x[u][v]; // grafo não-direcionado
            }
        }
    }

    // Função objetivo: minimizar soma dos pesos
    MPObjective* const objective = solver.MutableObjective();
    for (int u = 0; u < n; u++) {
        for (auto [w, v] : graph[u]) {
            if (u < v) // adiciona cada aresta apenas uma vez
                objective->SetCoefficient(x[u][v], w);
        }
    }
    objective->SetMinimization();

    // Restrições de fluxo
    for (int u = 0; u < n; u++) {
        LinearExpr flow;
        for (auto [w, v] : graph[u]) {
            flow += x[u][v];
            flow -= x[v][u]; // saída - entrada
        }
        if (u == s) solver.MakeRowConstraint(flow == 1);
        else if (u == d) solver.MakeRowConstraint(flow == -1);
        else solver.MakeRowConstraint(flow == 0);
    }

    MPSolver::ResultStatus result_status = solver.Solve();
    if (result_status != MPSolver::OPTIMAL) {
        cerr << "Solver não encontrou solução ótima.\n";
        return numeric_limits<double>::infinity();
    }

    return objective->Value();
}

int main() {
    vector<double> tempos;
    for (int x = 1; x <= 15; x++) {
        int n, m, s, d;
        vector<vector<pair<double,int>>> graph;
        create_graph(x, n, m, s, d, graph);

        auto start = chrono::high_resolution_clock::now();
        double dist = shortest_path_lp(n, s, d, graph);
        auto end = chrono::high_resolution_clock::now();

        chrono::duration<double> interval = end - start;
        cout << "LP n=" << n << " m=" << 2*m << " s=" << s << " d=" << d 
             << " dist=" << dist << " time=" << interval.count() << "s\n";
        tempos.push_back(interval.count());
    }
    double media = accumulate(tempos.begin(), tempos.end(), 0.0) / tempos.size();
    cout << "Média: " << media << "s\n";
    return 0;
}
