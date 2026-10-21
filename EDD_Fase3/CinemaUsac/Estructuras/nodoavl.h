#ifndef NODOAVL_H
#define NODOAVL_H

#include "../Modelos/funcion.h"

class NodoAVL {
public:
    Funcion funcion;
    int altura; // Vital para el factor de equilibrio
    NodoAVL* izquierdo;
    NodoAVL* derecho;

    NodoAVL(Funcion f);
};

#endif // NODOAVL_H