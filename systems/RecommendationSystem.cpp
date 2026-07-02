#include "RecommendationSystem.h"
#include <algorithm>
#include <unordered_map>
#include <cctype>
using namespace std;

static string normTag(const string& s) {
    string res;
    for (char c : s)
        if (isalnum(c)) res += tolower(c);
    return res;
}

vector<int> RecommendationSystem::recomendar(
    const set<int>& likedIds,
    const vector<Movie>& peliculas
) {
    if (likedIds.empty()) return {};

    // Paso 1: contar cuantas veces aparece cada genero/director en los likes
    // Ej: si le dio like a 3 peliculas de accion, pesoGeneros["accion"] = 3
    unordered_map<string, int> pesoGeneros;
    unordered_map<string, int> pesoDirectores;

    for (int id : likedIds) {
        if (id < 0 || id >= (int)peliculas.size()) continue;

        for (const string& g : peliculas[id].getGenres())
            pesoGeneros[normTag(g)]++;

        string dir = normTag(peliculas[id].getDirector());
        if (!dir.empty()) pesoDirectores[dir]++;
    }

    // Paso 2: puntuar todas las peliculas que el usuario NO ha likeado
    vector<pair<int, int>> candidatos;  // (puntaje, id)

    for (int i = 0; i < (int)peliculas.size(); i++) {
        if (likedIds.count(i)) continue;  // ya la tiene

        int puntaje = 0;

        // Generos en comun (x2 porque son el criterio principal)
        for (const string& g : peliculas[i].getGenres()) {
            auto it = pesoGeneros.find(normTag(g));
            if (it != pesoGeneros.end())
                puntaje += it->second * 2;
        }

        // Mismo director (x3, muy relevante)
        auto it = pesoDirectores.find(normTag(peliculas[i].getDirector()));
        if (it != pesoDirectores.end())
            puntaje += it->second * 3;

        // Popularidad general
        puntaje += peliculas[i].getLikes();

        if (puntaje > 0)
            candidatos.push_back({puntaje, i});
    }

    // Paso 3: ordenar por puntaje y retornar top 10
    sort(candidatos.begin(), candidatos.end(),
        [](const pair<int,int>& a, const pair<int,int>& b) {
            return a.first > b.first;
        });

    vector<int> resultado;
    int limite = min((int)candidatos.size(), 10);
    for (int k = 0; k < limite; k++)
        resultado.push_back(candidatos[k].second);

    return resultado;
}
