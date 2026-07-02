#ifndef RECOMMENDATIONSYSTEM_H
#define RECOMMENDATIONSYSTEM_H

#include <vector>
#include <set>
#include "../models/Movie.h"
using namespace std;

// Recomienda peliculas basandose en los gustos del usuario (likes)
// Algoritmo: extrae generos y directores de las peliculas con like,
// luego busca otras peliculas que comparten esos generos/directores
class RecommendationSystem {
public:
    // likedIds: IDs de peliculas a las que el usuario dio like
    // peliculas: lista completa de peliculas
    // Retorna: IDs de las peliculas recomendadas (hasta 10), ordenadas por puntaje
    vector<int> recomendar(
        const set<int>& likedIds,
        const vector<Movie>& peliculas
    );
};

#endif
