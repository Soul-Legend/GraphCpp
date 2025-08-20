/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#ifndef GRAFO_TCC
#define GRAFO_TCC

#include <algorithm>
#include <cassert>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

template <typename T>
T infinito() {
  if (std::numeric_limits<T>::has_infinity) {
    return std::numeric_limits<T>::infinity();
  }
  return std::numeric_limits<T>::max();
}

std::ifstream ler_arquivo(std::string caminho_arq) {
  std::ifstream arq(caminho_arq, std::ios_base::binary | std::ios_base::in);

  if (!arq.is_open()) {
    std::cerr << "Não foi possível ler o arquivo em " << caminho_arq
              << std::endl;

    exit(EXIT_FAILURE);
  }

  return arq;
}

template <typename TVertice = std::size_t, typename TPeso = double,
          typename TRotulo = std::string>
class Grafo {
private:
  using ListaAdj = std::vector<std::unordered_map<TVertice, TPeso>>;

  const std::size_t qtd_vertices;
  const std::vector<TRotulo> rotulos;

  // Guarda o qtd_arestas e o lista_adj lidos de le_arestas().
  const std::pair<std::size_t, ListaAdj> _arestas_tmp;
  const std::size_t qtd_arestas;
  const ListaAdj lista_adj;

  decltype(qtd_vertices) le_qtd_vertices(std::ifstream &arq) const {
    std::string cabecalho;
    arq >> cabecalho;
    assert(cabecalho == "*vertices");

    std::size_t num_vertices;
    arq >> num_vertices;
    return num_vertices;
  }

  decltype(rotulos) le_rotulos(std::ifstream &arq) const {
    std::vector<TRotulo> rotulos_tmp(qtdVertices() + 1);

    for (std::size_t i = 1; i <= qtdVertices(); ++i) {
      TVertice v;
      std::string rotulo;
      arq >> v;
      if (arq.peek() == ' ') {
        arq >> std::ws;
        getline(arq, rotulo);
      }

    // Se a linha estiver vazia, use o número do vértice como rótulo
      if (rotulo == "") {
          rotulos_tmp[v] = std::to_string(v);
      } else if (rotulo.size() >= 2 && rotulo[0] == '"' && // Remove as aspas da string de rótulo
          rotulo[rotulo.size() - 1] == '"') {
        rotulos_tmp[v] = rotulo.substr(1, rotulo.size() - 2);
      } else {
        rotulos_tmp[v] = std::move(rotulo);
      }
    }

    return rotulos_tmp;
  }

  decltype(rotulos) le_rotulos(std::vector<std::tuple<TVertice, TRotulo>> vertices) const {
    std::vector<TRotulo> rotulos_tmp(qtdVertices() + 1);

    for (const auto& vertice : vertices) {
      rotulos_tmp[std::get<0>(vertice)] = std::get<1>(vertice);
    }

    return rotulos_tmp;
  }

  std::pair<decltype(qtd_arestas), decltype(lista_adj)>
  le_arestas(std::ifstream &arq, bool dirigido) const {
    std::string cabecalho;
    arq >> cabecalho;
    std::string cabecalho_esperado = dirigido ? "*arcs" : "*edges";
    assert(cabecalho == cabecalho_esperado);

    std::size_t num_arestas = 0;
    ListaAdj lista_adj_tmp(qtdVertices() + 1);

    TVertice u, v;
    TPeso p;
    while (arq >> u >> v >> p) {
      ++num_arestas;
      lista_adj_tmp[u][v] = p;
      if (!dirigido) {
        lista_adj_tmp[v][u] = p;
      }
    }

    return { num_arestas, lista_adj_tmp };
  }

  std::pair<decltype(qtd_arestas), decltype(lista_adj)>
  le_arestas(std::vector<std::tuple<std::size_t, std::size_t, TPeso>> arestas) {
    ListaAdj lista_adj_tmp(qtdVertices() + 1);
    for (std::tuple<std::size_t, std::size_t, TPeso> aresta : arestas) {
      lista_adj_tmp[std::get<0>(aresta)][std::get<1>(aresta)] = std::get<2>(aresta);
    }
    return {arestas.size(), lista_adj_tmp};
  }

public:
  Grafo(std::ifstream &arq, bool dirigido=false)
      : qtd_vertices(le_qtd_vertices(arq)), rotulos(le_rotulos((arq))),
        _arestas_tmp(le_arestas(arq, dirigido)), qtd_arestas(_arestas_tmp.first),
        lista_adj(_arestas_tmp.second) {
    arq.close();
  };

  Grafo(std::vector<std::tuple<TVertice, TRotulo>> vertices,
        std::vector<std::tuple<std::size_t, std::size_t, TPeso>> arestas)
      : qtd_vertices(vertices.size()), rotulos(le_rotulos(vertices)),
        _arestas_tmp(le_arestas(arestas)), qtd_arestas(_arestas_tmp.first),
        lista_adj(_arestas_tmp.second) {};

  std::size_t qtdVertices() const {
    return qtd_vertices;
  }

  std::size_t qtdArestas() const {
    return qtd_arestas;
  }

  std::size_t grau(TVertice v) const {
    return lista_adj[v].size();
  }

  const TRotulo &rotulo(TVertice v) const {
    return rotulos[v];
  }

  const std::unordered_map<TVertice, TPeso> &vizinhos(TVertice v) const {
    return lista_adj[v];
  }

  bool haAresta(TVertice u, TVertice v) const {
    return lista_adj[u].contains(v);
  }

  TPeso peso(TVertice u, TVertice v) const {
    if (!haAresta(u, v)) {
      return infinito<TPeso>();
    }

    return lista_adj[u][v];
  }

  using Aresta = std::tuple<std::size_t, std::size_t, double>;
  using ListaArestas = std::vector<Aresta>;

  ListaArestas obterListaArestas() const {
    ListaArestas lista_arestas;

    for (std::size_t u = 1; u <= qtdVertices(); ++u) {
      for (std::pair<std::size_t, double> viz : vizinhos(u)) {
        std::size_t v = viz.first;
        double p = viz.second;

        lista_arestas.push_back({ u, v, p });
      }
    }

    std::sort(
        lista_arestas.begin(), lista_arestas.end(),
        [](Aresta a, Aresta b) { return std::get<2>(a) < std::get<2>(b); });

    return lista_arestas;
  }
};

#endif /* !GRAFO_TCC */
