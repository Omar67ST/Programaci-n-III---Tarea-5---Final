#ifndef SEARCHENGINE_H
#define SEARCHENGINE_H

#include <vector>
#include <set>
#include <string>
#include "../models/Movie.h"
#include "../structures/SuffixTrie.h"

using namespace std;

// Motor de busqueda: usa SOLO Suffix Tries.
//
// PROGRAMACION PARALELA:
//   - indexar(): lanza 5 hilos con std::async, uno por cada trie.
//     Cada hilo escribe en su propio trie (sin datos compartidos)
//     -> sin race conditions, sin mutex necesario.
//
//   - buscarGeneral(): lanza 2 hilos para buscar titulo y sinopsis
//     en paralelo y luego combina los resultados.
class SearchEngine {

    SuffixTrie trieTitulos;     // substring en titulos
    SuffixTrie trieSinopsis;    // substring en sinopsis (primeras 100 palabras)
    SuffixTrie trieGeneros;     // substring en generos
    SuffixTrie trieDirectores;  // substring en directores
    SuffixTrie trieReparto;     // substring en actores

    vector<string> tokenizar(const string& texto);

public:
    void indexar(const vector<Movie>& peliculas);
    set<int> buscarGeneral(const string& query);
    set<int> buscarPorTag(const string& tipo, const string& valor);
};

#endif
