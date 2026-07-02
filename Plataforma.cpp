#include "Plataforma.h"
#include "utils/CSVReader.h"
#include "patterns/RankingFactory.h"
#include <iostream>

using namespace std;

// Inicializacion del puntero estatico (empieza en nullptr)
Plataforma* Plataforma::instancia = nullptr;

// Constructor privado: crea la estrategia por defecto (relevancia)
Plataforma::Plataforma() {
    estrategiaRanking = RankingFactory::crear(1);
}

Plataforma::~Plataforma() {
    delete estrategiaRanking;
    // Los observers son propiedad del llamador, no se liberan aqui
}

// Singleton: devuelve siempre la misma instancia
Plataforma* Plataforma::getInstance() {
    if (instancia == nullptr)
        instancia = new Plataforma();
    return instancia;
}

// === Carga de datos ===

bool Plataforma::cargarCSV(const string& path) {
    CSVReader reader;
    peliculas = reader.loadCSV(path);
    if (peliculas.empty()) return false;
    buscador.indexar(peliculas);
    return true;
}

int Plataforma::cantidadPeliculas() const {
    return (int)peliculas.size();
}

const vector<Movie>& Plataforma::getPeliculas() const {
    return peliculas;
}

// === Busqueda ===

vector<int> Plataforma::buscarGeneral(const string& query) {
    set<int> idsSet = buscador.buscarGeneral(query);
    return vector<int>(idsSet.begin(), idsSet.end());
}

vector<int> Plataforma::buscarPorTag(const string& tipo, const string& valor) {
    set<int> idsSet = buscador.buscarPorTag(tipo, valor);
    return vector<int>(idsSet.begin(), idsSet.end());
}

// === Ranking ===

vector<int> Plataforma::rankear(const vector<int>& ids, const string& query) {
    return estrategiaRanking->rankear(ids, peliculas, query);
}

// === Acciones del usuario ===

bool Plataforma::darLike(int id) {
    if (id < 0 || id >= (int)peliculas.size()) return false;
    if (likedIds.count(id)) return false;  // ya tenia like

    peliculas[id].addLike();
    likedIds.insert(id);
    notificarObservers(peliculas[id]);  // Observer: avisar a todos
    return true;
}

bool Plataforma::agregarWatchLater(int id) {
    if (id < 0 || id >= (int)peliculas.size()) return false;
    if (watchLater.count(id)) return false;
    watchLater.insert(id);
    return true;
}

Movie& Plataforma::getPelicula(int id) {
    return peliculas[id];
}

// === Recomendaciones ===

vector<int> Plataforma::getRecomendaciones() {
    return recomendador.recomendar(likedIds, peliculas);
}

// === Getters ===

const set<int>& Plataforma::getLikedIds()   const { return likedIds; }
const set<int>& Plataforma::getWatchLater() const { return watchLater; }

// === Strategy ===

void Plataforma::setEstrategia(IRankingStrategy* nueva) {
    delete estrategiaRanking;
    estrategiaRanking = nueva;
}

string Plataforma::nombreEstrategia() const {
    return estrategiaRanking->nombre();
}

// === Observer ===

void Plataforma::agregarObserver(IObserver* observer) {
    observers.push_back(observer);
}

void Plataforma::notificarObservers(const Movie& pelicula) {
    for (IObserver* obs : observers)
        obs->onLike(pelicula);
}
