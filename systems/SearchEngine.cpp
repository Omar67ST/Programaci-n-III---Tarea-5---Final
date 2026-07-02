#include "SearchEngine.h"
#include <iostream>
#include <future>
#include <chrono>
#include <cctype>

using namespace std;

vector<string> SearchEngine::tokenizar(const string& texto) {
    vector<string> palabras;
    string actual;
    for (char c : texto) {
        if (isalnum(c))
            actual += tolower(c);
        else {
            if (!actual.empty()) { palabras.push_back(actual); actual.clear(); }
        }
    }
    if (!actual.empty()) palabras.push_back(actual);
    return palabras;
}

// Indexacion paralela: cada trie se construye en su propio hilo (sin mutexes)

void SearchEngine::indexar(const vector<Movie>& peliculas) {
    cout << "Indexando " << peliculas.size() << " peliculas (modo paralelo)..." << endl;

    auto inicio = chrono::high_resolution_clock::now();

    // --- Hilo 1: indexar titulos ---
    auto tareaT = async(launch::async, [&]() {
        for (int i = 0; i < (int)peliculas.size(); i++)
            for (const string& p : tokenizar(peliculas[i].getTitle()))
                trieTitulos.indexarPalabra(p, i);
    });

    // --- Hilo 2: indexar sinopsis (primeras 100 palabras por plot) ---
    auto tareaS = async(launch::async, [&]() {
        for (int i = 0; i < (int)peliculas.size(); i++) {
            vector<string> ps = tokenizar(peliculas[i].getPlot());
            int lim = min((int)ps.size(), 100);
            for (int j = 0; j < lim; j++)
                trieSinopsis.indexarPalabra(ps[j], i);
        }
    });

    // --- Hilo 3: indexar generos ---
    auto tareaG = async(launch::async, [&]() {
        for (int i = 0; i < (int)peliculas.size(); i++)
            for (const string& g : peliculas[i].getGenres())
                for (const string& p : tokenizar(g))
                    trieGeneros.indexarPalabra(p, i);
    });

    // --- Hilo 4: indexar directores ---
    auto tareaD = async(launch::async, [&]() {
        for (int i = 0; i < (int)peliculas.size(); i++)
            for (const string& p : tokenizar(peliculas[i].getDirector()))
                trieDirectores.indexarPalabra(p, i);
    });

    // --- Hilo 5: indexar reparto ---
    auto tareaR = async(launch::async, [&]() {
        for (int i = 0; i < (int)peliculas.size(); i++)
            for (const string& actor : peliculas[i].getCast())
                for (const string& p : tokenizar(actor))
                    trieReparto.indexarPalabra(p, i);
    });

    // Esperar a que todos los hilos terminen
    tareaT.get();
    tareaS.get();
    tareaG.get();
    tareaD.get();
    tareaR.get();

    auto fin = chrono::high_resolution_clock::now();
    double ms = chrono::duration<double, milli>(fin - inicio).count();

    cout << "Indexacion completada en " << ms << " ms." << endl;
}

// Busqueda paralela: titulos y sinopsis se consultan en hilos separados

set<int> SearchEngine::buscarGeneral(const string& query) {
    vector<string> palabras = tokenizar(query);
    set<int> resultados;

    for (const string& palabra : palabras) {
        // Buscar en titulos y sinopsis en paralelo
        auto fT = async(launch::async,
                        [&, palabra]() { return trieTitulos.buscar(palabra); });
        auto fS = async(launch::async,
                        [&, palabra]() { return trieSinopsis.buscar(palabra); });

        set<int> enTitulos  = fT.get();
        set<int> enSinopsis = fS.get();

        resultados.insert(enTitulos.begin(),  enTitulos.end());
        resultados.insert(enSinopsis.begin(), enSinopsis.end());
    }

    return resultados;
}

set<int> SearchEngine::buscarPorTag(const string& tipo, const string& valor) {
    vector<string> palabras = tokenizar(valor);
    set<int> resultados;

    SuffixTrie* trie = nullptr;
    if      (tipo == "genero")   trie = &trieGeneros;
    else if (tipo == "director") trie = &trieDirectores;
    else if (tipo == "reparto")  trie = &trieReparto;
    else return {};

    for (const string& palabra : palabras) {
        set<int> encontrados = trie->buscar(palabra);
        resultados.insert(encontrados.begin(), encontrados.end());
    }

    return resultados;
}
