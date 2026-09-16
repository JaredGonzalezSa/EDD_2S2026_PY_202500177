#include "nodobeneficio.h"

NodoBeneficio::NodoBeneficio(Beneficio b) {
    beneficio = b;
    siguiente = nullptr;
    anterior = nullptr;
}