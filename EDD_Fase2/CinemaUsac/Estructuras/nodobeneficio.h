#ifndef NODOBENEFICIO_H
#define NODOBENEFICIO_H

#include "../Modelos/beneficio.h"

class NodoBeneficio {
public:
    Beneficio beneficio;
    NodoBeneficio* siguiente;
    NodoBeneficio* anterior;

    NodoBeneficio(Beneficio b);
};

#endif // NODOBENEFICIO_H