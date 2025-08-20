#include "grafo.hh"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <unordered_set>

// Função para encontrar a coloração mínima utilizando o algoritmo de Lawler
std::vector<int> colorirVertices(Grafo<> &grafo) {
    std::size_t num_vertices = grafo.qtdVertices();
    std::vector<int> cores(num_vertices, -1); // Inicializa as cores como -1
    std::vector<bool> cores_disponiveis(num_vertices, true);

    cores[0] = 0; // Atribui a primeira cor ao primeiro vértice

    // Atribuição gulosa de cores aos vértices
    for (std::size_t u = 1; u < num_vertices; u++) {
        // Marca as cores usadas pelos vizinhos como indisponíveis
        for (auto vizinho : grafo.vizinhos(u + 1)) {
            if (cores[vizinho.first - 1] != -1) {
                cores_disponiveis[cores[vizinho.first - 1]] = false;
            }
        }

        // Encontra a menor cor disponível
        int cor;
        for (cor = 0; cor < num_vertices; cor++) {
            if (cores_disponiveis[cor]) {
                break;
            }
        }

        cores[u] = cor; // Atribui a cor ao vértice atual

        // Restaura a disponibilidade das cores
        for (auto vizinho : grafo.vizinhos(u + 1)) {
            if (cores[vizinho.first - 1] != -1) {
                cores_disponiveis[cores[vizinho.first - 1]] = true;
            }
        }
    }

    return cores;
}

// Função para imprimir o resultado conforme o formato do enunciado
void imprimirResultado(const std::vector<int> &cores) {
    int numero_cromatico = *std::max_element(cores.begin(), cores.end()) + 1;

    // Primeira linha: número cromático
    std::cout << numero_cromatico << '\n';

    // Segunda linha: cores atribuídas, separadas por vírgula e espaço
    for (std::size_t i = 0; i < cores.size(); ++i) {
        std::cout << cores[i] + 1; // Ajusta para 1-based
        if (i < cores.size() - 1) {
            std::cout << ", ";
        }
    }
    std::cout << '\n';
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "uso: A2_coloracao <arquivo_entrada>" << std::endl;
        return EXIT_FAILURE;
    }

    std::string caminho_arq = argv[1];
    auto arq = ler_arquivo(caminho_arq);

    Grafo<> g(arq);

    // Realiza a coloração
    std::vector<int> cores = colorirVertices(g);

    // Imprime o resultado no formato correto
    imprimirResultado(cores);

    return EXIT_SUCCESS;
}
