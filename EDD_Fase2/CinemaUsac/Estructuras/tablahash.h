#ifndef TABLAHASH_H
#define TABLAHASH_H

#include "nodohash.h"
#include <string>
#include <iostream>

using namespace std;

class TablaHash {
private:
    int tamano;
    int funcionHash(string codigo); // Convierte el código a un índice

public:
    NodoHash** tabla; // Arreglo dinámico de punteros (Los Buckets)
    int cantidad_reservas;

    TablaHash();

    void insertar(Reserva r);
    Reserva* buscar(string codigo_reserva);
    void eliminar(string codigo_reserva);
};

#endif // TABLAHASH_H