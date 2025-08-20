/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#include "A1_1.hh"
#include <cstdlib>
#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

std::pair<std::vector<double>, std::vector<std::size_t>>
dijkstra(const Grafo<> &g, std::size_t s) {
  std::vector<double> dist(g.qtdVertices() + 1, infinito<double>());
  std::vector<std::size_t> ancestral(g.qtdVertices() + 1, 0);

  dist[s] = 0;

  std::set<std::pair<double, int>> pq;
  for (std::size_t u = 1; u <= g.qtdVertices(); ++u) {
    pq.emplace(dist[u], u);
  }

  while (!pq.empty()) {
    std::pair<double, int> primeiro_elemento = *pq.begin();
    int u = primeiro_elemento.second;

    pq.erase(pq.begin());

    for (std::pair<std::size_t, double> p : g.vizinhos(u)) {
      std::size_t v = p.first;
      double w = p.second;
      if (dist[u] + w >= dist[v]) {
        continue;
      }

      pq.erase(pq.find({ dist[v], v }));

      dist[v] = dist[u] + w;
      ancestral[v] = u;

      pq.emplace(dist[v], v);
    }
  }

  return { dist, ancestral };
}

int main(int argc, char *argv[]) {
  if (argc <= 1 || argc > 3) {
    std::cerr << "uso: A1_4 <arquivo_entrada> <vértice>" << std::endl;

    return EXIT_FAILURE;
  }

  std::string caminho_arq = argv[1];
  auto arq = ler_arquivo(caminho_arq);

  Grafo<> g(arq);

  std::size_t s = std::stoull(argv[2]);

  std::pair<std::vector<double>, std::vector<std::size_t>> p = dijkstra(g, s);
  std::vector<double> dist = p.first;
  std::vector<std::size_t> ancestral = p.second;

  for (std::size_t u = 1; u <= g.qtdVertices(); ++u) {
    std::cout << u << ": ";

    std::vector<std::size_t> caminho = { u };
    for (std::size_t v = ancestral[u]; v != 0; v = ancestral[v]) {
      caminho.push_back(v);
    }

    for (int i = caminho.size() - 1; i >= 0; --i) {
      std::cout << caminho[i];

      if (i != 0) {
        std::cout << ",";
      }
    }

    std::cout << "; d=" << dist[u] << std::endl;
  }

  return EXIT_SUCCESS;
}
