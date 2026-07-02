#ifndef RANKINGFACTORY_H
#define RANKINGFACTORY_H

#include "IRankingStrategy.h"

// Patron Factory: crea la estrategia de ranking segun el numero pedido

class RankingFactory {
public:
    // tipo 1 = Relevancia | 2 = Popularidad | 3 = Fecha
    static IRankingStrategy* crear(int tipo) {
        switch (tipo) {
            case 1: return new RankingRelevancia();
            case 2: return new RankingPopularidad();
            case 3: return new RankingFecha();
            default: return new RankingRelevancia();
        }
    }
};

#endif
