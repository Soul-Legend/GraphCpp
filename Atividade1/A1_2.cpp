#include "A1_1.hh"

#include <iostream>
#include <queue>
#include <cmath>
#include <set>
using namespace std;

typedef size_t TVertice;
typedef double TPeso;
typedef string TRotulo;


std::pair<vector<long long int>, vector<vector<TVertice>>> busca_em_largura (Grafo<>& grafo, TVertice indice_vertice_s) {
    // configurando todos os vértices
    // Indíces devem sempre ser acessados com -1 pois os vértices começam do 1
    bool conhecidos[grafo.qtdVertices()] = {false};
    vector<long long int> distancias(grafo.qtdVertices(), infinito<long long int>());
    vector<vector<TVertice>> antecessores(grafo.qtdVertices());
    
    // configurando o vértice de origem
    conhecidos[indice_vertice_s-1] = true;
    distancias.at(indice_vertice_s-1) = 0;

    // preparando fila de visitas
    queue<TVertice> fila;
    fila.push(indice_vertice_s);

    // propagação das visitas
    while (!fila.empty()) {
        // visitando o vértice u
        TVertice vertice_anterior = fila.front();
        fila.pop();
        unordered_map<TVertice, TPeso> vizinhos = grafo.vizinhos(vertice_anterior);
        for (pair<TVertice, TPeso> vizinho : vizinhos) {
            if (conhecidos[vizinho.first-1] == false) {
                // conhecendo o vértice v
                conhecidos[vizinho.first-1] = true;
                distancias.at(vizinho.first-1) = distancias[vertice_anterior-1] + 1;
                antecessores.at(vizinho.first-1).push_back(vertice_anterior);
                fila.push(vizinho.first);
            }
        }
    }

    return make_pair(distancias, antecessores);
}


void print_resultado(pair<vector<long long int>, vector<vector<TVertice>>> resultado) {
    vector<long long int> distancias = resultado.first;
    vector<vector<TVertice>> antecessores = resultado.second;

    std::set<long long int> possiveis_distancias(distancias.begin(), distancias.end()); 
    for (long long int distancia_atual : possiveis_distancias) {
        cout << distancia_atual << ": ";
        string delimitador = "";
        for (size_t i = 0; i < distancias.size(); i++) {
            if (distancias[i] == distancia_atual) {
                cout << delimitador << i + 1;
                delimitador = ",";
            }
        }
        cout << endl;
    }
}

int main (int argc, char *argv[]) {
    if (argc <= 1 || argc > 3) {
        cerr << "uso: A1_2 <arquivo_entrada> <indice_do_vertice_s>" << endl;
        return EXIT_FAILURE;
    }

    string caminho_do_arq = argv[1];
    TVertice vertice_busca = stoi(argv[2]);

    ifstream arq = ler_arquivo(caminho_do_arq);
    Grafo<> g(arq);
    pair<vector<long long int>, std::vector<std::vector<TVertice>>> resultado_busca_em_largura = busca_em_largura(g, vertice_busca);
    print_resultado(resultado_busca_em_largura);
    return EXIT_SUCCESS;
}