#ifndef IRANKINGSTRATEGY_H
#define IRANKINGSTRATEGY_H

#include <vector>
#include <string>
#include <algorithm>
#include <cctype>
#include "../models/Movie.h"

using namespace std;

// ============================================================
// PATRON STRATEGY
// Define la interfaz comun para todos los algoritmos de ranking.
// Permite cambiar el criterio de ordenamiento en tiempo de ejecucion
// sin modificar el codigo del motor de busqueda.
// ============================================================

class IRankingStrategy {
public:
    virtual ~IRankingStrategy() = default;

    // Recibe los IDs encontrados por el buscador y los ordena
    // segun el criterio de esta estrategia
    virtual vector<int> rankear(
        const vector<int>& ids,
        const vector<Movie>& peliculas,
        const string& query
    ) = 0;

    virtual string nombre() const = 0;
};

// ------------------------------------------------------------
// Estrategia 1: Por relevancia (coincidencia + popularidad)
// ------------------------------------------------------------
class RankingRelevancia : public IRankingStrategy {
public:
    string nombre() const override { return "Por relevancia"; }

    vector<int> rankear(const vector<int>& ids,
                        const vector<Movie>& peliculas,
                        const string& query) override
    {
        auto toLower = [](const string& s) {
            string r = s; for (char& c : r) c = tolower(c); return r;
        };
        string q = toLower(query);

        vector<pair<double, int>> puntajes;
        puntajes.reserve(ids.size());

        for (int id : ids) {
            if (id < 0 || id >= (int)peliculas.size()) continue;
            const Movie& p = peliculas[id];

            double score = p.getLikes() * 2.0 + p.getSearchCount() * 0.5;
            if (p.getReleaseYear() >= 2010) score += 3.0;
            else if (p.getReleaseYear() >= 2000) score += 1.5;

            if (toLower(p.getTitle()).find(q) != string::npos) score += 10.0;
            if (toLower(p.getPlot()).find(q)  != string::npos) score += 3.0;

            puntajes.push_back({score, id});
        }

        sort(puntajes.begin(), puntajes.end(),
             [](const pair<double,int>& a, const pair<double,int>& b){
                 return a.first > b.first; });

        vector<int> res;
        res.reserve(puntajes.size());
        for (auto& p : puntajes) res.push_back(p.second);
        return res;
    }
};

// ------------------------------------------------------------
// Estrategia 2: Por popularidad (mas likes primero)
// ------------------------------------------------------------
class RankingPopularidad : public IRankingStrategy {
public:
    string nombre() const override { return "Por popularidad (likes)"; }

    vector<int> rankear(const vector<int>& ids,
                        const vector<Movie>& peliculas,
                        const string&) override
    {
        vector<pair<int,int>> puntajes;
        puntajes.reserve(ids.size());
        for (int id : ids)
            if (id >= 0 && id < (int)peliculas.size())
                puntajes.push_back({peliculas[id].getLikes(), id});

        sort(puntajes.begin(), puntajes.end(),
             [](const pair<int,int>& a, const pair<int,int>& b){
                 return a.first > b.first; });

        vector<int> res;
        res.reserve(puntajes.size());
        for (auto& p : puntajes) res.push_back(p.second);
        return res;
    }
};

// ------------------------------------------------------------
// Estrategia 3: Por fecha (mas recientes primero)
// ------------------------------------------------------------
class RankingFecha : public IRankingStrategy {
public:
    string nombre() const override { return "Por fecha (mas recientes)"; }

    vector<int> rankear(const vector<int>& ids,
                        const vector<Movie>& peliculas,
                        const string&) override
    {
        vector<pair<int,int>> puntajes;
        puntajes.reserve(ids.size());
        for (int id : ids)
            if (id >= 0 && id < (int)peliculas.size())
                puntajes.push_back({peliculas[id].getReleaseYear(), id});

        sort(puntajes.begin(), puntajes.end(),
             [](const pair<int,int>& a, const pair<int,int>& b){
                 return a.first > b.first; });

        vector<int> res;
        res.reserve(puntajes.size());
        for (auto& p : puntajes) res.push_back(p.second);
        return res;
    }
};

#endif
