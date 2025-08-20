/* Trabalho feito por:
 * Matheus Fernandes Bigolin (22200371)
 * Pedro Henrique de Sena Trombini Taglialenha (22203674)
 * Vitor Praxedes Calegari (22200379)
 */

#ifndef GRAFO_HH
#define GRAFO_HH

#include <fstream>
#include <string>

template <typename T>
T infinito();

std::ifstream ler_arquivo(std::string caminho_arq);

#include "grafo.cpp"

#endif /* !GRAFO_HH */
