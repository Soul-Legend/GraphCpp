/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#include "A1_1.hh"
#include <iostream>
#include <iomanip>
#include <vector>
#include <limits>

typedef size_t TVertice;
typedef double TPeso;
typedef std::string TRotulo;

std::vector<std::vector<TPeso>> floyd_warshall(const Grafo<>& g) {
  // Inicializa a matriz de distâncias com infinito
  std::vector<std::vector<TPeso>> dist(g.qtdVertices() + 1,
    std::vector<TPeso>(g.qtdVertices() + 1, infinito<TPeso>()));

  // Preenche as distâncias iniciais
  for (TVertice u = 1; u <= g.qtdVertices(); ++u) {
    dist[u][u] = 0; // A distância de um vértice para si mesmo é zero
    for (std::pair<std::size_t, double> p : g.vizinhos(u)) {
      std::size_t v = p.first;
      double peso = p.second;
      dist[u][v] = peso; // A distância entre vértices conectados por arestas
    }
  }

  // Algoritmo de Floyd-Warshall
  for (TVertice k = 1; k <= g.qtdVertices(); ++k) {
    for (TVertice i = 1; i <= g.qtdVertices(); ++i) {
      for (TVertice j = 1; j <= g.qtdVertices(); ++j) {
        if (dist[i][j] > dist[i][k] + dist[k][j]) {
          dist[i][j] = dist[i][k] + dist[k][j];
        }
      }
    }
  }

  return dist;
}

void print_floyd_warshall(const std::vector<std::vector<TPeso>>& dist) {
  for (TVertice i = 1; i < dist.size(); ++i) {
    std::cout << i << ":";
    for (TVertice j = 1; j < dist[i].size(); ++j) {
      if (dist[i][j] == infinito<TPeso>()) {
        std::cout << "INF";
      } else {
        std::cout << std::fixed << std::setprecision(0) << dist[i][j];
      }
      if (j != dist[i].size() - 1) {
        std::cout << ",";
      }
    }
    std::cout << std::endl;
  }
}

int main(int argc, char* argv[]) {
  if (argc <= 1 || argc > 2) {
    std::cerr << "uso: A1_5 <arquivo_entrada>" << std::endl;
    return EXIT_FAILURE;
  }

  std::string caminho_arq = argv[1];
  auto arq = ler_arquivo(caminho_arq);
  Grafo<> g(arq);

  // Executa o algoritmo de Floyd-Warshall
  std::vector<std::vector<TPeso>> dist = floyd_warshall(g);

  // Imprime o resultado da matriz de distâncias
  print_floyd_warshall(dist);

  return EXIT_SUCCESS;
}
