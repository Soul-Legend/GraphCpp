// Só um arquivo para testar o A1_1.hh. Não incluir no VPL.

#include "A1_1.hh"
#include <cstdlib>
#include <iostream>

int main(int argc, char *argv[]) {
  if (argc <= 1 || argc > 3) {
    std::cerr << "uso: A1_i <arquivo_entrada>" << std::endl;

    return EXIT_FAILURE;
  }

  std::string caminho_arq = argv[1];
  auto arq = ler_arquivo(caminho_arq);

  Grafo g(arq);

  std::cout << "Número de vértices: " << g.qtdVertices() << std::endl;
  std::cout << "Número de arestas: " << g.qtdArestas() << std::endl;

  for (std::size_t v = 1; v <= g.qtdVertices(); ++v) {
    std::cout << "Vértice " << v << " \"" << g.rotulo(v) << "\" (grau "
              << g.grau(v) << "): " << std::endl;

    auto vizinhos_v = g.vizinhos(v);
    for (auto [u, peso] : vizinhos_v) {
      std::cout << "  -(" << peso << ")-> " << u << std::endl;
    }
  }

  return EXIT_SUCCESS;
}
