#include "A1_1.hh"

#include <iostream>
#include <algorithm>
#include <map>
using namespace std;

typedef size_t TVertice;
typedef double TPeso;
typedef string TRotulo;


pair<bool, pair<TVertice, TVertice>>  existe_aresta_nao_visitada(Grafo<> grafo, TVertice vertice, map<pair<TVertice, TVertice>, bool>& conhecidas) {
    // Aresta de acesso o segundo vértice é sempre maior que o primeiro
    pair<TVertice, TVertice> aresta_de_acesso;
    unordered_map<TVertice, TPeso> vizinhos = grafo.vizinhos(vertice);
    for (pair<TVertice, TPeso> vizinho: vizinhos) {
        if (vertice < vizinho.first) {
            aresta_de_acesso = make_pair(vertice, vizinho.first);
        } else {
            aresta_de_acesso = make_pair(vizinho.first, vertice);
        }
        if (!conhecidas[aresta_de_acesso]) {
            // Aresta de retorno o segundo vértice é sempre o desconhecido
            pair<TVertice, TVertice> aresta_de_retorno = make_pair(vertice, vizinho.first);
            return make_pair(true, aresta_de_retorno);
        }
    }
    return make_pair(false, make_pair(-1, -1));
}


TVertice obtem_vertice_ligado_a_aresta(Grafo<> grafo) {
    for (TVertice v = 0; v < grafo.qtdVertices(); v++) {
        if (grafo.grau(v) > 0) {
            return v;
        }
    }
    return -1;
}


map<pair<TVertice, TVertice>, bool> obtem_todas_arestas(Grafo<> grafo) {
    map<pair<TVertice, TVertice>, bool> conhecidas;
    for (TVertice v = 0; v < grafo.qtdVertices(); v++) {
        unordered_map<TVertice, TPeso> vizinhos = grafo.vizinhos(v);
        for (pair<TVertice, TPeso> u : vizinhos) {
            if (u.first >= v) {
                conhecidas.emplace(make_pair(v,u.first), false);
            }
        }
    }
    return conhecidas;
}


pair<bool, vector<TVertice>> buscarSubcicloEuleriano(Grafo<> grafo, TVertice vertice, map<pair<TVertice, TVertice>, bool>& conhecidas) {
    vector<TVertice> ciclo(1, vertice);
    TVertice vertice_t = vertice;
    do {
        // Só prossegue se existir uma aresta não-visitada conectada a Ciclo
        pair<bool, pair<TVertice, TVertice>> resultado_existe_aresta = existe_aresta_nao_visitada(grafo, vertice, conhecidas);
        bool existe_aresta_nao_visistada = resultado_existe_aresta.first;
        pair<TVertice, TVertice> aresta = resultado_existe_aresta.second;

        if (!existe_aresta_nao_visistada) {
            return make_pair(false, vector<TVertice>{});
        }
        else {
            vertice = aresta.second;
            // Ordena corretamente vértices na aresta
            if (aresta.first > aresta.second) {
                aresta = make_pair(aresta.second, aresta.first);
            }
            conhecidas[aresta] = true;
            // Adiciona o vértice v ao final do ciclo.
            ciclo.push_back(vertice);
        }
    } while (vertice_t != vertice);

    // Para todo vértice x no Ciclo que tenha uma aresta adjacente não visitada.
    for (size_t i = 0; i < ciclo.size(); i++) {
        if (existe_aresta_nao_visitada(grafo, ciclo[i], conhecidas).first) {
            pair<bool, vector<TVertice>> respostaSubCiclo = buscarSubcicloEuleriano(grafo, ciclo[i], conhecidas);

            if (!respostaSubCiclo.first) {
                return make_pair(false, vector<TVertice>{});
            }
            
            auto iterator = next(ciclo.begin(), i);
            ciclo.insert(iterator , respostaSubCiclo.second.begin(), respostaSubCiclo.second.end());
        }
    }

    return make_pair(true, ciclo);
}


pair<bool, vector<TVertice>> hierholzer(Grafo<> grafo) {
    map<pair<TVertice, TVertice>, bool> conhecidas = obtem_todas_arestas(grafo);
    
    TVertice vertice = obtem_vertice_ligado_a_aresta(grafo);
    if (vertice == -1) {
        return make_pair(false, vector<TVertice>{});
    }

    pair<bool, vector<TVertice>> pair = buscarSubcicloEuleriano(grafo, vertice, conhecidas);

    if (!pair.first) {
        return make_pair(false, vector<TVertice>{});
    }
    else {
        // Se alguma aresta não é conhecida, retorna (false, {})
        bool pelo_menos_uma_desconhecida = false;
        for (std::pair<std::pair<TVertice, TVertice>, bool> entrada_map: conhecidas) {
            if (!entrada_map.second) {
                pelo_menos_uma_desconhecida = true;
            }
        }
        if (pelo_menos_uma_desconhecida) {
            return make_pair(false, vector<TVertice>{});
        }
        // Se não, retorna (true, Ciclo)
        else {
            return make_pair(true, pair.second);
        }
    }
}


void print_resposta_hierholzer (pair<bool, vector<TVertice>> resposta_hierholzer) {
    cout << resposta_hierholzer.first << endl;
    if (resposta_hierholzer.first) {
        string delimitador = "";
        for (size_t i = 0; i < resposta_hierholzer.second.size(); i++) {
            cout << delimitador << resposta_hierholzer.second[i];
            delimitador = ",";
        }
        cout << endl;
    }
}


int main (int argc, char *argv[]) {
    if (argc <= 1 || argc > 2) {
        cerr << "uso: A1_3 <arquivo_entrada>" << endl;
        return EXIT_FAILURE;
    }

    string caminho_do_arq = argv[1];

    ifstream arq = ler_arquivo(caminho_do_arq);
    Grafo<> g(arq);
    
    pair<bool, vector<TVertice>> resposta_hierholzer = hierholzer(g);

    print_resposta_hierholzer(resposta_hierholzer);

    return EXIT_SUCCESS;
}