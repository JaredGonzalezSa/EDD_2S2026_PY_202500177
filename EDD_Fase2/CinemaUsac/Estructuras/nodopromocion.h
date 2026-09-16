#ifndef NODOPROMOCION_H
#define NODOPROMOCION_H

#include "../Modelos/promocion.h"

class NodoPromocion {
public:
    Promocion promocion;
    NodoPromocion* siguiente;

    NodoPromocion(Promocion p);
};

#endif // NODOPROMOCION_H