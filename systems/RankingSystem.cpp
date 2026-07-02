#include "RankingSystem.h"
#include <algorithm>
#include <cctype>
using namespace std;

static string toLower(const string& s) {
    string res = s;
    for (char& c : res) c = tolower(c);
    return res;
}

double RankingSystem::calcularPuntaje(const Movie& pelicula, const string& query) {
    double puntaje = 0.0;

    // Popularidad: likes tienen el mayor peso
    puntaje += pelicula.getLikes() * 2.0;

    // Veces buscada anteriormente
    puntaje += pelicula.getSearchCount() * 0.5;

    // Peliculas recientes tienen una pequena ventaja
    if (pelicula.getReleaseYear() >= 2010) puntaje += 3.0;
    else if (pelicula.getReleaseYear() >= 2000) puntaje += 1.5;

    // Coincidencia exacta en el titulo vale mucho mas
    string tituloMin = toLower(pelicula.getTitle());
    string queryMin  = toLower(query);
    if (tituloMin.find(queryMin) != string::npos)
        puntaje += 10.0;

    // Coincidencia en la sinopsis vale menos
    string plotMin = toLower(pelicula.getPlot());
    if (plotMin.find(queryMin) != string::npos)
        puntaje += 3.0;

    return puntaje;
}

vector<int> RankingSystem::rankear(
    const vector<int>& ids,
    const vector<Movie>& peliculas,
    const string& query
) {
    vector<pair<double, int>> puntajes;
    puntajes.reserve(ids.size());

    for (int id : ids) {
        if (id >= 0 && id < (int)peliculas.size()) {
            double p = calcularPuntaje(peliculas[id], query);
            puntajes.push_back({p, id});
        }
    }

    // Ordenar de mayor a menor puntaje
    sort(puntajes.begin(), puntajes.end(),
        [](const pair<double,int>& a, const pair<double,int>& b) {
            return a.first > b.first;
        });

    vector<int> resultado;
    resultado.reserve(puntajes.size());
    for (auto& par : puntajes)
        resultado.push_back(par.second);

    return resultado;
}
