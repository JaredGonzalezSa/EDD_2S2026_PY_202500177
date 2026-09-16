#ifndef LISTABENEFICIOS_H
#define LISTABENEFICIOS_H

#include "nodobeneficio.h"

class ListaBeneficios {
public:
    NodoBeneficio* primero;
    NodoBeneficio* ultimo;

    ListaBeneficios();
    void insertar(Beneficio b);
};

#endif // LISTABENEFICIOS_H