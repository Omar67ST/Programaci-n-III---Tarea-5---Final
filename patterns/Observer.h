#ifndef OBSERVER_H
#define OBSERVER_H

#include <iostream>
#include "../models/Movie.h"

using namespace std;

// Patron Observer: notifica a los suscriptores cuando el usuario da Like

class IObserver {
public:
    virtual ~IObserver() = default;
    // Se llama automaticamente cuando el usuario da like a una pelicula
    virtual void onLike(const Movie& pelicula) = 0;
};

// Observador concreto: muestra una notificacion al recibir un like
class NotificadorLike : public IObserver {
public:
    void onLike(const Movie& pelicula) override {
        cout << "  [Notificacion] Le diste Like a \""
             << pelicula.getTitle() << "\". "
             << "Recomendaciones actualizadas." << endl;
    }
};

#endif
