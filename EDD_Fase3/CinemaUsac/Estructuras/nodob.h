#ifndef NODOB_H
#define NODOB_H

#include "../Modelos/cliente.h"

class NodoB {
public:
    // Al ser Orden 4, el nodo soporta máximo 3 claves y 4 hijos.
    Cliente claves[3];
    NodoB* hijos[4];
    int n;              // Contador de claves actuales en el nodo
    bool hoja;          // Bandera matemática para saber si es el final del árbol

    NodoB(bool es_hoja);
};

#endif // NODOB_H