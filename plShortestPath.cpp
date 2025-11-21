#include <iomanip>
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cmath> 
#include "gurobi_c++.h"

using namespace std;

// =====================
//  ESTRUTURA PARA ARMAZENAR ARESTAS DIRECIONADAS
// =====================

struct Edge {
    int u, v;
    double weight;
};

// =====================
//  ARQUIVOS DE ENTRADA
// =====================

string get_input_file(int x) {
    return "input/graph_" + to_string(x) + ".txt";
}

string get_input_file_alt(int x) {
    string num = (x < 10 ? "0" : "") + to_string(x);
    return "input/arq" + num + ".in";
}

// =====================
//  LEITURA DE GRAFO COM FALLBACK
// =====================

void read_edges_lp(int x, int &n, size_t &m_dir, int &s, int &d, vector<Edge> &edges) {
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

    int m_orig;
    f >> n >> m_orig >> s >> d;
    edges.clear();

    for (int i = 0; i < m_orig; i++) {
        int u, v;
        double w;
        f >> u >> v >> w;

        edges.push_back({u, v, w});
        edges.push_back({v, u, w});
    }
    f.close();
    m_dir = edges.size();
}

// =====================
//  CAMINHO DO MENOR CAMINHO VIA LP
// =====================

double shortest_path_lp(int n, size_t m_dir, int source, int dest, const vector<Edge> &edges) {
    try {
        GRBEnv env = GRBEnv();
        GRBModel model = GRBModel(env);
        model.set(GRB_IntParam_OutputFlag, 0); // desativa logs do Gurobi

        vector<GRBVar> x_vars(m_dir);
        for (size_t i = 0; i < m_dir; i++) {
            x_vars[i] = model.addVar(0.0, 1.0, 0.0, GRB_CONTINUOUS,
                                     "x_" + to_string(edges[i].u) + "_" + to_string(edges[i].v) + "_" + to_string(i));
        }

        GRBLinExpr objective = 0;
        for (size_t i = 0; i < m_dir; i++) objective += edges[i].weight * x_vars[i];
        model.setObjective(objective, GRB_MINIMIZE);

        for (int node = 0; node < n; node++) {
            GRBLinExpr flow_balance = 0;
            for (size_t i = 0; i < m_dir; i++) {
                if (edges[i].u == node) flow_balance -= x_vars[i];
                if (edges[i].v == node) flow_balance += x_vars[i];
            }
            if (node == source) model.addConstr(flow_balance == -1);
            else if (node == dest) model.addConstr(flow_balance == 1);
            else model.addConstr(flow_balance == 0);
        }

        model.optimize();

        if (model.get(GRB_IntAttr_Status) == GRB_OPTIMAL)
            return model.get(GRB_DoubleAttr_ObjVal);
        else
            return -1.0;

    } catch (...) {
        // não imprime nada, só retorna -1
        return -1.0;
    }
}

void EscoheIntervalo(int inicio, int fim){
    int n, s, d;
    size_t m_dir;
    vector<Edge> edges;

    for(int i = inicio; i <= fim; i++){
        read_edges_lp(i, n, m_dir, s, d, edges);
        double dist = shortest_path_lp(n, m_dir, s, d, edges);

        if(floor(dist) == dist) {
            cout << (int)dist << endl;
        } else {
            cout << fixed << setprecision(3) << dist << endl;
        }
    }
}

// =====
// MAIN
// =====

int main() {

    EscoheIntervalo(1, 10); //Escolha o intervalo dos arquivos. Ex: arq01 ate arq10 
    
    return 0;
}
