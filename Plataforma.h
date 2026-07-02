#ifndef PLATAFORMA_H
#define PLATAFORMA_H

#include <vector>
#include <set>
#include <string>

#include "models/Movie.h"
#include "systems/SearchEngine.h"
#include "systems/RecommendationSystem.h"
#include "patterns/IRankingStrategy.h"
#include "patterns/Observer.h"

using namespace std;

// Nucleo del sistema (Singleton). Tambien es el sujeto del patron Observer.

class Plataforma {

    // --- Singleton: constructor privado ---
    Plataforma();

    static Plataforma* instancia;  // la unica instancia

    // --- Estado de la sesion ---
    vector<Movie>   peliculas;
    SearchEngine    buscador;
    RecommendationSystem recomendador;

    set<int> likedIds;
    set<int> watchLater;

    // --- Strategy: algoritmo de ranking intercambiable ---
    IRankingStrategy* estrategiaRanking;

    // --- Observer: lista de observadores de eventos ---
    vector<IObserver*> observers;

    void notificarObservers(const Movie& pelicula);

public:
    // Singleton: punto de acceso global
    static Plataforma* getInstance();

    // No permitir copias (regla del Singleton)
    Plataforma(const Plataforma&)            = delete;
    Plataforma& operator=(const Plataforma&) = delete;

    ~Plataforma();

    // === Carga de datos ===
    bool cargarCSV(const string& path);
    int  cantidadPeliculas() const;
    const vector<Movie>& getPeliculas() const;

    // === Busqueda ===
    vector<int> buscarGeneral(const string& query);
    vector<int> buscarPorTag(const string& tipo, const string& valor);

    // === Ranking (usa la estrategia actual) ===
    vector<int> rankear(const vector<int>& ids, const string& query);

    // === Acciones del usuario ===
    bool darLike(int id);          // retorna false si ya tenia like
    bool agregarWatchLater(int id); // retorna false si ya estaba
    Movie& getPelicula(int id);

    // === Recomendaciones ===
    vector<int> getRecomendaciones();

    // === Getter de estado ===
    const set<int>& getLikedIds()   const;
    const set<int>& getWatchLater() const;

    // === Strategy: cambiar criterio de ranking ===
    void setEstrategia(IRankingStrategy* nueva);
    string nombreEstrategia() const;

    // === Observer: registrar observadores ===
    void agregarObserver(IObserver* observer);
};

#endif
