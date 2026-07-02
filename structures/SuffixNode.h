#ifndef SUFFIXNODE_H
#define SUFFIXNODE_H

#include <unordered_map>
#include <set>
using namespace std;

// Nodo del Suffix Trie
// Cada nodo representa un caracter en el camino desde la raiz
// y guarda los IDs de las peliculas que contienen el substring
// formado por los caracteres desde la raiz hasta este nodo
struct SuffixNode {
    unordered_map<char, SuffixNode*> hijos;
    set<int> idsPeliculas;  // peliculas que tienen este substring
    bool esFin;             // marca fin de un sufijo completo

    SuffixNode() : esFin(false) {}
};

#endif
