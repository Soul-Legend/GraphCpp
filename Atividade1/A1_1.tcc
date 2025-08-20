/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#ifndef A1_1_TCC
#define A1_1_TCC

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
      arq >> v >> std::ws;

      std::string rotulo;
      getline(arq, rotulo);

      // Remove as aspas da string de rótulo.
      if (rotulo.size() >= 2 && rotulo[0] == '"' &&
          rotulo[rotulo.size() - 1] == '"') {
        rotulos_tmp[v] = rotulo.substr(1, rotulo.size() - 2);
      } else {
        rotulos_tmp[v] = std::move(rotulo);
      }
    }

    return rotulos_tmp;
  }

  std::pair<decltype(qtd_arestas), decltype(lista_adj)>
  le_arestas(std::ifstream &arq) const {
    std::string cabecalho;
    arq >> cabecalho;
    assert(cabecalho == "*edges");

    std::size_t num_arestas = 0;
    ListaAdj lista_adj_tmp(qtdVertices() + 1);

    TVertice u, v;
    TPeso p;
    while (arq >> u >> v >> p) {
      ++num_arestas;
      lista_adj_tmp[u][v] = p;
      lista_adj_tmp[v][u] = p;
    }

    return { num_arestas, lista_adj_tmp };
  }

public:
  Grafo(std::ifstream &arq)
      : qtd_vertices(le_qtd_vertices(arq)), rotulos(le_rotulos((arq))),
        _arestas_tmp(le_arestas(arq)), qtd_arestas(_arestas_tmp.first),
        lista_adj(_arestas_tmp.second) {
    arq.close();
  };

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
};

#endif /* !A1_1_TCC */
