/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#include "grafo.hh"
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include <tuple>


// Função para retornar os índices ordenados do maior para o menor
std::vector<int> ordenar_indices_por_tempo(const std::vector<long long int>& tempo_fim_visita) {
    // Cria um vetor de índices
    std::vector<int> indices(tempo_fim_visita.size());
    for (int i = 0; i < indices.size(); ++i) {
        indices[i] = i;
    }

    // Ordena os índices com base nos valores correspondentes em tempo_fim_visita
    std::sort(indices.begin(), indices.end(), [&tempo_fim_visita](int a, int b) {
        return tempo_fim_visita[a] > tempo_fim_visita[b];
    });

    return indices;
}




void dfsVisit(
  Grafo<> &grafo,
  int vertice_origem,
  std::vector<bool> &conhecidos,
  std::vector<long long int> &tempo_inicio_visita,
  std::vector<int> &antecessores,
  std::vector<long long int> &tempo_fim_visita,
  long long int &tempo) {
    
    conhecidos[vertice_origem] = true;
    tempo = tempo + 1;
    tempo_inicio_visita[vertice_origem] = tempo;
    for (std::pair<std::size_t, double> pair : grafo.vizinhos(vertice_origem+1)) {
      int vizinho = pair.first - 1;
      if (!conhecidos[vizinho]) {
        antecessores[vizinho] = vertice_origem + 1;
        dfsVisit(grafo, vizinho, conhecidos, tempo_inicio_visita, antecessores, tempo_fim_visita, tempo);
      }
    }
    tempo = tempo + 1;
    tempo_fim_visita[vertice_origem] = tempo;
}


std::tuple<std::vector<bool>, std::vector<long long int>, std::vector<int>,
           std::vector<long long int>>
dfs_mod(Grafo<> &grafo, std::vector<long long int> tempo_fim_visita_base) {
  // Configurando todos os vértices
  std::vector<bool> conhecidos(grafo.qtdVertices(), false);
  std::vector<long long int> tempo_inicio_visita(grafo.qtdVertices(),
                                                 infinito<long long int>());
  std::vector<long long int> tempo_fim_visita(grafo.qtdVertices(),
                                              infinito<long long int>());
  std::vector<int> antecessores(grafo.qtdVertices(), -1);

  // Configurando tempo de início
  long long int tempo = 0;

  std::vector<int> vertices_ord_tempo_decr = ordenar_indices_por_tempo(tempo_fim_visita_base); 

  for (int vertice : vertices_ord_tempo_decr) {
    if (!conhecidos[vertice]) {
      dfsVisit(grafo, vertice, conhecidos, tempo_inicio_visita, antecessores,
               tempo_fim_visita, tempo);
    }
  }
  return { conhecidos, tempo_inicio_visita, antecessores, tempo_fim_visita };
}


std::tuple<std::vector<bool>, std::vector<long long int>, std::vector<int>,
           std::vector<long long int>>
dfs(Grafo<> &grafo) {
  // Configurando todos os vértices
  std::vector<bool> conhecidos(grafo.qtdVertices(), false);
  std::vector<long long int> tempo_inicio_visita(grafo.qtdVertices(),
                                                 infinito<long long int>());
  std::vector<long long int> tempo_fim_visita(grafo.qtdVertices(),
                                              infinito<long long int>());
  std::vector<int> antecessores(grafo.qtdVertices(), -1);

  // Configurando tempo de início
  long long int tempo = 0;

  for (int vertice = 0; vertice < grafo.qtdVertices(); vertice++) {

    if (!conhecidos[vertice]) {
      dfsVisit(grafo, vertice, conhecidos, tempo_inicio_visita, antecessores,
               tempo_fim_visita, tempo);
    }
  }
  return { conhecidos, tempo_inicio_visita, antecessores, tempo_fim_visita };
}


std::vector<int> cfc(Grafo<> grafo) {

  std::tuple<std::vector<bool>, std::vector<long long int>, std::vector<int>, std::vector<long long int>> dfs_result = dfs(grafo);
  std::vector<bool> conhecidos = std::get<0>(dfs_result);
  std::vector<long long int> tempo_inicio_visita = std::get<1>(dfs_result);
  std::vector<int> antecessores = std::get<2>(dfs_result);
  std::vector<long long int> tempo_fim_visita = std::get<3>(dfs_result);

  // Criar grafo transposto de G, chamado de GT
  std::vector<std::tuple<std::size_t, std::size_t, double>> arestasTransposta;
  std::vector<std::tuple<std::size_t, std::size_t, double>> arestas = grafo.obterListaArestas();
  for (std::tuple<std::size_t, std::size_t, double> aresta : arestas) {
    // Inverte-se todos os arcos para GT
    arestasTransposta.push_back({std::get<1>(aresta), std::get<0>(aresta), std::get<2>(aresta)});
  }

  std::vector<std::tuple<std::size_t, std::string>> vertices;
  // Obtem todos os vertices do grafo G
  for (std::size_t vertice = 1; vertice <= grafo.qtdVertices(); vertice++) {
    vertices.push_back({vertice, grafo.rotulo(vertice)});
  }

  Grafo<> grafoTransposto(vertices, arestasTransposta);

  // Chamar a DFS para que ele execute o laço, selecionando
  // vértices em ordem decrescente de tempo_fim_visita

  std::tuple<std::vector<bool>, std::vector<long long int>, std::vector<int>, std::vector<long long int>> dfs_result_T = dfs_mod(grafoTransposto, tempo_fim_visita);
  std::vector<bool> conhecidos_t = std::get<0>(dfs_result_T);
  std::vector<long long int> tempo_inicio_visita_t = std::get<1>(dfs_result_T);
  std::vector<int> antecessores_t = std::get<2>(dfs_result_T);
  std::vector<long long int> tempo_fim_visita_t = std::get<3>(dfs_result_T);

  // Dar saída de cada árvore na floresta em profundidade
  // em AT como uma componente fortemente conexa
  return antecessores_t;
}


int encontraIndiceDoVertice(std::vector<int> antecessores_t, int value) {
  for (int indx = 0; indx < antecessores_t.size(); indx++) {
    if (antecessores_t[indx] == value) {
      return indx;
    }
  }
  return -1;
}


void printResult(std::vector<int> antecessores_t) {
  std::string delimitador = ",";
  // Para todo vértice
  for (int indx = 0; indx < antecessores_t.size(); indx++) {
    // Se o vértice não ter antecessor
    if (antecessores_t[indx] == -1) {
      // Imprime o vértice
      int vertice = indx + 1;
      std::cout << vertice;
      // Enquanto houverem vertices com antecessores, percorre a árvore
      int indiceDoVertice = encontraIndiceDoVertice(antecessores_t, vertice);
      while (indiceDoVertice != -1) { // Se for == -1 então a árvore acabou
        // Imprima o vértice
        vertice = indiceDoVertice + 1;
        std::cout << delimitador << vertice;
        indiceDoVertice = encontraIndiceDoVertice(antecessores_t, vertice);
      }
      std::cout << std::endl;
    }
  }
}


int main(int argc, char *argv[]) {
  if (argc <= 1 || argc > 2) {
    std::cerr << "uso: A2_1 <arquivo_entrada>" << std::endl;

    return EXIT_FAILURE;
  }

  std::string caminho_arq = argv[1];
  auto arq = ler_arquivo(caminho_arq);

  Grafo<> g(arq, true);

  std::vector<int> antecessores_t = cfc(g);

  printResult(antecessores_t);
  return EXIT_SUCCESS;
}