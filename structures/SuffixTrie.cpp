#include "SuffixTrie.h"
using namespace std;

SuffixTrie::SuffixTrie() {
    raiz = new SuffixNode();
}

SuffixTrie::~SuffixTrie() {
    destruir(raiz);
}

void SuffixTrie::destruir(SuffixNode* nodo) {
    if (!nodo) return;
    for (auto& par : nodo->hijos)
        destruir(par.second);
    delete nodo;
}

void SuffixTrie::insertarSufijo(const string& sufijo, int idPelicula) {
    SuffixNode* actual = raiz;
    for (char c : sufijo) {
        if (actual->hijos.find(c) == actual->hijos.end())
            actual->hijos[c] = new SuffixNode();
        actual = actual->hijos[c];
        // Guardamos el ID en CADA nodo del camino
        // Asi al buscar "bar" el nodo 'r' ya tiene todos los IDs
        actual->idsPeliculas.insert(idPelicula);
    }
    actual->esFin = true;
}

void SuffixTrie::indexarPalabra(const string& palabra, int idPelicula) {
    // Insertamos todos los sufijos de la palabra
    // Sufijo de longitud >= 2 para evitar explosion de nodos con letras sueltas
    for (int i = 0; i < (int)palabra.size(); i++) {
        if ((int)palabra.size() - i >= 2)
            insertarSufijo(palabra.substr(i), idPelicula);
    }
}

set<int> SuffixTrie::buscar(const string& query) const {
    SuffixNode* actual = raiz;
    for (char c : query) {
        auto it = actual->hijos.find(c);
        if (it == actual->hijos.end())
            return {};  // no hay ninguna pelicula con este substring
        actual = it->second;
    }
    return actual->idsPeliculas;
}
