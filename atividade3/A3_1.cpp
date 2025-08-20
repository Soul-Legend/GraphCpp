/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#include "grafo.hh"
#include <climits>
#include <iostream>
#include <queue>
#include <vector>

// Função auxiliar para executar a busca em largura
bool bfs(std::vector<std::vector<int>> &residual, int s, int t, std::vector<int> &pai) {
    std::vector<bool> visitado(residual.size(), false);
    std::queue<int> fila;
    fila.push(s);
    visitado[s] = true;
    pai[s] = -1;

    while (!fila.empty()) {
        int u = fila.front();
        fila.pop();

        for (size_t v = 0; v < residual.size(); ++v) {
            if (!visitado[v] && residual[u][v] > 0) {
                fila.push(v);
                pai[v] = u;
                visitado[v] = true;
                if (v == t) return true;
            }
        }
    }
    return false;
}

// Implementação do algoritmo de Edmonds-Karp
int edmondsKarp(Grafo<> &grafo, int s, int t) {
    int fluxoMaximo = 0;
    size_t n = grafo.qtdVertices();
    std::vector<std::vector<int>> residual(n, std::vector<int>(n, 0));

    for (size_t u = 1; u <= n; ++u) {
        for (std::pair<std::size_t, double> aresta : grafo.vizinhos(u)) {
            residual[u - 1][aresta.first - 1] = aresta.second;
        }
    }

    std::vector<int> pai(n);
    while (bfs(residual, s - 1, t - 1, pai)) {
        int caminhoFluxo = INT_MAX;
        for (int v = t - 1; v != s - 1; v = pai[v]) {
            int u = pai[v];
            caminhoFluxo = std::min(caminhoFluxo, residual[u][v]);
        }

        for (int v = t - 1; v != s - 1; v = pai[v]) {
            int u = pai[v];
            residual[u][v] -= caminhoFluxo;
            residual[v][u] += caminhoFluxo;
        }

        fluxoMaximo += caminhoFluxo;
    }
    return fluxoMaximo;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        std::cerr << "uso: A3_1 <arquivo_entrada> <s> <t>" << std::endl;
        return EXIT_FAILURE;
    }

    std::string caminho_arq = argv[1];
    int s = std::atoi(argv[2]);
    int t = std::atoi(argv[3]);
    auto arq = ler_arquivo(caminho_arq);

    Grafo<> g(arq, true);

    int fluxoMaximo = edmondsKarp(g, s, t);
    std::cout << fluxoMaximo << std::endl;

    return EXIT_SUCCESS;
}
