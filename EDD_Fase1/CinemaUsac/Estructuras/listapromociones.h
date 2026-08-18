#ifndef LISTAPROMOCIONES_H
#define LISTAPROMOCIONES_H

#include "nodopromocion.h"
#include <iostream>

using namespace std;

class ListaPromociones {
public:
    NodoPromocion* primero;
    NodoPromocion* ultimo;

    ListaPromociones();
    void insertar(Promocion p);
    void agregarBeneficioAPromocion(string codPromo, Beneficio b);
};

#endif // LISTAPROMOCIONES_H