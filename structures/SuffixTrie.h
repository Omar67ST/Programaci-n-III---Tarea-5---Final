#ifndef SUFFIXTRIE_H
#define SUFFIXTRIE_H

#include "SuffixNode.h"
#include <string>
#include <set>
using namespace std;

// Suffix Trie: arbol de caracteres que permite buscar substrings
//
// Para cada palabra indexada (ej: "barco"), insertamos TODOS sus sufijos:
//   "barco", "arco", "rco", "co", "o"
// Cada sufijo se inserta desde la raiz, caracter a caracter.
// En cada nodo del camino guardamos el ID de la pelicula.
//
// Al buscar "bar", seguimos raiz->b->a->r y obtenemos todos los IDs
// de peliculas que tienen una palabra con "bar" como substring.
class SuffixTrie {
    SuffixNode* raiz;

    // Inserta un sufijo completo en el trie
    void insertarSufijo(const string& sufijo, int idPelicula);

    // Libera memoria recursivamente
    void destruir(SuffixNode* nodo);

public:
    SuffixTrie();
    ~SuffixTrie();

    // Indexa una palabra: inserta todos sus sufijos de longitud >= 2
    void indexarPalabra(const string& palabra, int idPelicula);

    // Busca un string y retorna los IDs de peliculas que lo contienen
    // como substring en alguna de sus palabras indexadas
    set<int> buscar(const string& query) const;
};

#endif
