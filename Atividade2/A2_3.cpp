/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#include "grafo.hh"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>

class UnionFind {
private:
  std::vector<int> p, rank, tamanho_conjuntos;
  int num_conjuntos;

public:
  UnionFind(int num_elementos) {
    p = std::vector<int>(num_elementos);
    std::iota(p.begin(), p.end(), 0);

    rank.assign(num_elementos, 0);
    tamanho_conjuntos.assign(num_elementos, 1);
    num_conjuntos = num_elementos;
  }

  int encontrarConjunto(int i) {
    if (p[i] == i) {
      return i;
    }

    p[i] = encontrarConjunto(p[i]);

    return p[i];
  }

  bool saoMesmoConjunto(int i, int j) {
    return encontrarConjunto(i) == encontrarConjunto(j);
  }

  int numConjuntosDisjuntos() {
    return num_conjuntos;
  }

  int tamanhoConjunto(int i) {
    return tamanho_conjuntos[encontrarConjunto(i)];
  }

  void unir(int i, int j) {
    if (saoMesmoConjunto(i, j)) {
      return;
    }

    int x = encontrarConjunto(i), y = encontrarConjunto(j);
    if (rank[x] > rank[y]) {
      std::swap(x, y);
    }

    p[x] = y;

    if (rank[x] == rank[y]) {
      ++rank[y];
    }

    tamanho_conjuntos[y] += tamanho_conjuntos[x];
    --num_conjuntos;
  }
};

using ArvoreGeradoraMinima = std::vector<std::pair<std::size_t, std::size_t>>;

std::pair<ArvoreGeradoraMinima, double> kruskal(const Grafo<> &g) {
  auto lista_arestas = g.obterListaArestas();

  ArvoreGeradoraMinima agm;
  agm.reserve(g.qtdVertices() - 1);
  double custo_agm = 0;

  UnionFind subarvores(g.qtdVertices() + 1);
  for (auto &aresta : lista_arestas) {
    if (agm.size() == g.qtdVertices() - 1) {
      break;
    }

    std::size_t u = std::get<0>(aresta), v = std::get<1>(aresta);
    double p = std::get<2>(aresta);

    if (subarvores.saoMesmoConjunto(u, v)) {
      continue;
    }
    subarvores.unir(u, v);

    agm.push_back({ u, v });
    custo_agm += p;
  }

  return { agm, custo_agm };
}

int main(int argc, char *argv[]) {
  if (argc <= 1 || argc > 2) {
    std::cerr << "uso: A2_3 <arquivo_entrada>" << std::endl;

    return EXIT_FAILURE;
  }

  std::string caminho_arq = argv[1];
  auto arq = ler_arquivo(caminho_arq);

  Grafo<> g(arq);

  auto resultado = kruskal(g);
  ArvoreGeradoraMinima agm = resultado.first;
  double custo_agm = resultado.second;

  std::cout << custo_agm << '\n';

  for (std::size_t agm_i = 0; agm_i < agm.size(); ++agm_i) {
    if (agm_i != 0) {
      std::cout << ", ";
    }

    auto aresta = agm[agm_i];
    std::size_t u = aresta.first, v = aresta.second;

    std::cout << u << "-" << v;
  }
  std::cout << '\n';

  return EXIT_SUCCESS;
}
