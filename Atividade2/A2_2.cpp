/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#include "grafo.hh"
#include <iostream>
#include <string>
#include <vector>
#include <stack>

// Função auxiliar para realizar a busca em profundidade (DFS) e empilhar vértices após a visita
void dfsTopologico(Grafo<> &grafo, int vertice, std::vector<bool> &visitado, std::stack<int> &pilha) {
    // Marca o vértice atual como visitado
    visitado[vertice] = true;

    // Itera sobre todos os vizinhos do vértice atual
    for (const auto &vizinho : grafo.vizinhos(vertice + 1)) {
        int indiceVizinho = vizinho.first - 1; // Ajusta o índice do vizinho para zero-based
        if (!visitado[indiceVizinho]) {
            // Realiza a DFS recursivamente no vizinho não visitado
            dfsTopologico(grafo, indiceVizinho, visitado, pilha);
        }
    }
    // Após visitar todos os vizinhos, empilha o vértice atual
    pilha.push(vertice);
}

// Função para obter a ordenação topológica do grafo
std::vector<int> ordenacaoTopologica(Grafo<> &grafo) {
    // Vetor para armazenar quais vértices foram visitados
    std::vector<bool> visitado(grafo.qtdVertices(), false);
    // Pilha para armazenar a ordem topológica dos vértices
    std::stack<int> pilha;

    // Realiza a DFS em todos os vértices do grafo
    for (int i = 0; i < grafo.qtdVertices(); i++) {
        if (!visitado[i]) {
            // Chama a função DFS no vértice não visitado
            dfsTopologico(grafo, i, visitado, pilha);
        }
    }

    // Armazena a ordem topológica resultante
    std::vector<int> ordemTopologica;
    while (!pilha.empty()) {
        ordemTopologica.push_back(pilha.top() + 1); // Ajusta para índice 1-based
        pilha.pop();
    }
    return ordemTopologica; // Retorna a ordem topológica final
}

int main(int argc, char *argv[]) {
    // Verifica o número correto de argumentos passados para o programa
    if (argc != 2) {
        std::cerr << "uso: A2_2 <arquivo_entrada>" << std::endl;
        return EXIT_FAILURE;
    }

    // Lê o caminho do arquivo de entrada a partir dos argumentos do programa
    std::string caminho_arq = argv[1];
    auto arq = ler_arquivo(caminho_arq);

    // Cria um grafo direcionado com base no arquivo de entrada
    Grafo<> g(arq, true);

    // Calcula a ordem topológica do grafo
    std::vector<int> ordemTopologica = ordenacaoTopologica(g);
    
    // Exibe a ordem topológica conforme o formato especificado
    for (size_t i = 0; i < ordemTopologica.size(); ++i) {
        std::cout << g.rotulo(ordemTopologica[i]); // Exibe o rótulo do vértice
        if (i < ordemTopologica.size() - 1) {
            std::cout << " -> "; // Formata a saída
        }
    }
    std::cout << std::endl;

    return EXIT_SUCCESS; // Retorna sucesso na execução do programa
}
