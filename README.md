🗺️ MC558 – Projeto de Implementação 1

Este repositório contém a implementação de cinco algoritmos para cálculo de caminho mínimo em grafos ponderados, conforme especificado no projeto da disciplina MC558: Projeto e Análise de Algoritmos II (UNICAMP).

O objetivo do trabalho é avaliar a precisão e desempenho de diferentes abordagens para encontrar o menor caminho entre dois vértices em um grafo realista de grande escala, pensando em aplicações logísticas.

📦 Algoritmos Implementados

Dijkstra Clássico (Min-Heap)

Implementação tradicional usando fila de prioridade.

Pesos armazenados como double.

Focado em alta precisão.

Dijkstra com Otimização de Dial

Estrutura de buckets (Dial’s algorithm).

Pesos convertidos para inteiro.

Focado em alta velocidade.

Dijkstra Bidirecional

Execução simultânea a partir da origem e destino.

Usa double.

Melhora desempenho mantendo precisão.

Dijkstra Bidirecional com Dial

Combina busca bidirecional e buckets.

Pesos aproximados como inteiros.

Focado em máxima velocidade.

Caminho Mínimo via Programação Linear

Formulação como PL.

Resolução via solver externo.

▶️ Como Compilar
Versão sem Programação Linear
g++ -std=c++17 src/main.cpp -O3 -o run

Versão com Programação Linear

A forma específica de linkagem será definida posteriormente pela disciplina.

⏱️ Benchmark

O desempenho dos algoritmos foi avaliado utilizando:

✅ std::chrono
✅ Google Benchmark (https://github.com/google/benchmark
)

🔍 Objetivos do Benchmark

Comparar tempo de execução dos cinco métodos.

Avaliar impacto de:

Representação dos pesos (double vs int).

Estruturas de dados (Min-Heap vs Buckets).

Busca simples vs bidirecional.

Ferramenta std::chrono

Relógio utilizado para medições simples envolvendo apenas o trecho do algoritmo, após o carregamento do grafo.

Exemplo:

auto start = std::chrono::high_resolution_clock::now();
dijkstra(...);
auto end = std::chrono::high_resolution_clock::now();
auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(end - start).count();

Ferramenta Google Benchmark

Usada para medições mais precisas e repetidas automaticamente.

Exemplo simplificado:

static void BM_Dijkstra(benchmark::State& state) {
    for (auto _ : state) {
        dijkstra(...);
    }
}
BENCHMARK(BM_Dijkstra);
BENCHMARK_MAIN();

📊 Resultados Espremidos
Algoritmo	Precisão	Velocidade	Pesos
Dijkstra Clássico	Alta	Média	double
Dial	Média	Alta	int
Bidirecional	Alta	Alta	double
Bidirecional + Dial	Média	Máxima	int
Linear Programming	Alta	Baixa	double
📥 Entrada

A primeira linha contém:

N M S D


Em seguida, M linhas:

U V W


Exemplo:

72396 500193 14735 57282
1 0 211.937
2 0 398.454
...

📤 Saída

Único número: distância mínima de S até D.
Exemplos:

520.552   # alta precisão
521       # valor aproximado

✅ Conclusões (resumo)

Algoritmos com double → Mais precisos, porém mais lentos.

Algoritmos com Dial / int → Perdem um pouco de precisão, mas são muito mais rápidos.

Busca bidirecional traz benefícios interessantes, especialmente quando combinada com Dial.

Google Benchmark fornece medições mais estáveis e repetidas em comparação ao std::chrono.

👨‍💻 Autor

Lucas Félix