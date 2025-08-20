#include "grafo.hh"
#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>

// Função auxiliar para a busca em largura (BFS) no Hopcroft-Karp
bool bfs(const std::vector<std::vector<int>> &grafo, std::vector<int> &parU, std::vector<int> &parV, std::vector<int> &dist) {
    std::queue<int> fila;
    const int NIL = 0;
    const int INF = std::numeric_limits<int>::max();

    for (size_t u = 1; u < parU.size(); ++u) {
        if (parU[u] == NIL) {
            dist[u] = 0;
            fila.push(u);
        } else {
            dist[u] = INF;
        }
    }
    dist[NIL] = INF;

    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();

        if (dist[u] < dist[NIL]) {
            for (int v : grafo[u]) {
                if (dist[parV[v]] == INF) {
                    dist[parV[v]] = dist[u] + 1;
                    fila.push(parV[v]);
                }
            }
        }
    }
    return dist[NIL] != INF;
}

// Função auxiliar para a busca em profundidade (DFS) no Hopcroft-Karp
bool dfs(const std::vector<std::vector<int>> &grafo, std::vector<int> &parU, std::vector<int> &parV, std::vector<int> &dist, int u) {
    const int NIL = 0;

    if (u != NIL) {
        for (int v : grafo[u]) {
            if (dist[parV[v]] == dist[u] + 1 && dfs(grafo, parU, parV, dist, parV[v])) {
                parV[v] = u;
                parU[u] = v;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }
    return true;
}

// Implementação do algoritmo de Hopcroft-Karp
int hopcroftKarp(const Grafo<> &grafo, std::vector<std::pair<int, int>> &emparelhamento) {
    size_t numVerticesU = grafo.qtdVertices() / 2;
    size_t numVertices = grafo.qtdVertices();
    std::vector<std::vector<int>> listaAdj(numVertices + 1);

    for (size_t u = 1; u <= numVerticesU; ++u) {
        for (const auto &vizinho : grafo.vizinhos(u)) {
            listaAdj[u].push_back(vizinho.first);
        }
    }

    std::vector<int> parU(numVerticesU + 1, 0);
    std::vector<int> parV(numVertices + 1, 0);
    std::vector<int> dist(numVerticesU + 1);

    const int NIL = 0;
    int emparelhamentoMaximo = 0;

    while (bfs(listaAdj, parU, parV, dist)) {
        for (size_t u = 1; u <= numVerticesU; ++u) {
            if (parU[u] == NIL && dfs(listaAdj, parU, parV, dist, u)) {
                emparelhamentoMaximo++;
            }
        }
    }

    for (size_t u = 1; u <= numVerticesU; ++u) {
        if (parU[u] != NIL) {
            emparelhamento.emplace_back(u, parU[u]);
        }
    }

    return emparelhamentoMaximo;
}

// Função principal
int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Uso: hopcroft_karp <arquivo_entrada>" << std::endl;
        return EXIT_FAILURE;
    }

    std::string caminhoArquivo = argv[1];
    auto arquivo = ler_arquivo(caminhoArquivo);

    Grafo<> grafo(arquivo, false);
    std::vector<std::pair<int, int>> emparelhamento;

    int emparelhamentoMaximo = hopcroftKarp(grafo, emparelhamento);

    std::cout << emparelhamentoMaximo << std::endl;
    for (auto it = emparelhamento.begin(); it != emparelhamento.end(); ++it) {
        std::cout << it->first << "-" << it->second;
        if (std::next(it) != emparelhamento.end()) {
            std::cout << ", ";
        }
    }

    return EXIT_SUCCESS;
}
