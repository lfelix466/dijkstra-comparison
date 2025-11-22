🗺️ MC558 – Projeto de Implementação
Shortest-Path Algorithms em Grafos Ponderados

Autor: Lucas Félix
Disciplina: MC558 – Projeto e Análise de Algoritmos II – UNICAMP

Este repositório contém a implementação de cinco algoritmos de caminho mínimo em grafos ponderados, conforme especificado no projeto da disciplina.
O objetivo é comparar corretude, desempenho e aplicabilidade dos métodos em grafos de grande escala, considerando cenários reais de logística e transporte.

📦 Algoritmos Implementados
🔹 1. Dijkstra Clássico (Min-Heap)

Implementação tradicional com fila de prioridade (heap binário).

🔹 2. Dijkstra com Otimização de Dial

Versão especializada para pesos inteiros pequenos, utilizando estrutura Dial.

🔹 3. Dijkstra Bidirecional com Dial

Busca simultânea a partir do vértice inicial e final para acelerar o processo.

🔹 4. Formulação como Programação Linear (PL)

Modelagem do problema de menor caminho como um PL, resolvido via Gurobi.

▶️ Como Compilar
🔧 Versão Padrão (Sem Programação Linear)

Compile qualquer arquivo (exceto plShortestPath.cpp) usando:

g++ -std=c++17 src/arquivo.cpp -O3 -o run

🔧 Versão com Programação Linear (Usando Gurobi)

É necessário possuir uma licença válida do Gurobi.

g++ -std=c++17 -o plShortestPath plShortestPath.cpp \
-I"${GUROBI_HOME}/include" \
-L"${GUROBI_HOME}/lib" \
-lgurobi_c++ -lgurobi120

▶️ Ambiente Utilizado no Desenvolvimento (Windows)

O projeto foi desenvolvido em Windows + Visual Studio Community 2022 utilizando CMake.

Passo a passo adotado:

Abrir o Visual Studio Code no diretório do CMakeLists.txt.

Instalar extensões:

CMake

CMake Tools

Selecionar o compilador:
Visual Studio Community 2022 Release – amd64 (pode ser outro, 
mas esse foi testado e suporta o google benchmark)

Usar o botão Build do VS Code e depois executar usando a seta inferior (Launch).

Modo Release é obrigatório para rodar o Gurobi (exige otimização do compilador).

Debug ou Release funcionam para os demais algoritmos.

A versão Debug é recomendada para comparação entre métodos devido ao overhead reduzido de otimizações.

🧪 Benchmark

Foram usadas duas abordagens para medir desempenho:

✅ std::chrono

Medição interna simples para comparação rápida.

✅ Google Benchmark

Repositório oficial:
https://github.com/google/benchmark

Como rodar o Google Benchmark:

Na pasta Google_benchmark/, execute:

cmake --build build --config Release
.\build\Release\run_benchmarks.exe --benchmark_report_aggregates_only=false --benchmark_min_time=1 --benchmark_repetitions=5
