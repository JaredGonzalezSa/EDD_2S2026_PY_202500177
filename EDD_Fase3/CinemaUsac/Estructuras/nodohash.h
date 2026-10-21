#ifndef NODOHASH_H
#define NODOHASH_H

#include "../Modelos/reserva.h"

class NodoHash {
public:
    Reserva reserva;
    NodoHash* siguiente; // Puntero para encadenar colisiones

    NodoHash(Reserva r);
};

#endif // NODOHASH_H