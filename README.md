🗺️ MC558 – Projeto de Implementação: Shortest-Path Algorithms em Grafos Ponderados

Autor: Lucas Félix
Disciplina: MC558 – Projeto e Análise de Algoritmos II – UNICAMP

Este repositório contém a implementação de cinco algoritmos de caminho mínimo em grafos ponderados. O objetivo é comparar corretude, desempenho e aplicabilidade dos métodos em grafos de grande escala, considerando cenários reais de logística e transporte.

⚠️ Observações Importantes

Para alterar os arquivos a serem testados, basta escolher o intervalo na função EscolherIntervalo.

No Google Benchmark, altere o número das funções create_graph ou create_graph_converted, dependendo do método escolhido.

📦 Algoritmos Implementados

Dijkstra Clássico (Min-Heap)
Implementação tradicional usando fila de prioridade (heap binário).

Dijkstra com Otimização de Dial
Versão especializada para pesos inteiros pequenos, utilizando a estrutura Dial.

Dijkstra Bidirecional com Dial
Busca simultânea a partir do vértice inicial e final para acelerar o processo.

Formulação como Programação Linear (PL)
Modela o problema do menor caminho como um programa linear, resolvido via Gurobi.

▶️ Como Compilar
🔧 Versão Padrão (Sem Programação Linear)

Compile qualquer arquivo (exceto plShortestPath.cpp) usando:

g++ -std=c++17 src/arquivo.cpp -O3 -o run

🔧 Versão com Programação Linear (Usando Gurobi)

É necessário possuir uma licença válida do Gurobi:

g++ -std=c++17 -o plShortestPath plShortestPath.cpp \
-I"${GUROBI_HOME}/include" \
-L"${GUROBI_HOME}/lib" \
-lgurobi_c++ -lgurobi120

💻 Ambiente de Desenvolvimento (Windows + Visual Studio)

Abrir o Visual Studio Code no diretório do CMakeLists.txt.

Instalar extensões:

CMake

CMake Tools

Selecionar o compilador:

Visual Studio Community 2022 Release – amd64 (testado e compatível com Google Benchmark)

Usar o botão Build no VS Code.

Executar usando a seta inferior (Launch).

O modo Release é obrigatório para rodar o Gurobi (exige otimização do compilador). (Comente a parte de gurobi para mudar
para DEBUG).
Debug ou Release funcionam para os demais algoritmos.
A versão Debug é recomendada para comparação entre métodos, devido ao overhead reduzido das otimizações.

🧪 Benchmark

Foram usadas duas abordagens para medir desempenho:

std::chrono
Medição interna simples para comparação rápida.

Google Benchmark

Repositório oficial: https://github.com/google/benchmark

Como rodar o Google Benchmark

Se configurou no Windows conforme acima, compile e execute normalmente.
Se estiver usando outro ambiente:

cd Google_benchmark
mkdir build
cd build
cmake ..
cmake --build .
./run_benchmarks --benchmark_report_aggregates_only=false --benchmark_min_time=1 --benchmark_repetitions=5
