#ifndef RANKINGSYSTEM_H
#define RANKINGSYSTEM_H

#include <vector>
#include <string>
#include "../models/Movie.h"
using namespace std;

// Ordena una lista de IDs de peliculas segun su importancia para una busqueda
// Criterios: coincidencia en titulo, likes, busquedas anteriores, anio
class RankingSystem {
public:
    vector<int> rankear(
        const vector<int>& ids,
        const vector<Movie>& peliculas,
        const string& query
    );

private:
    double calcularPuntaje(const Movie& pelicula, const string& query);
};

#endif
