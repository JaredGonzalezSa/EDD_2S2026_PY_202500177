#include "listabeneficios.h"

ListaBeneficios::ListaBeneficios() {
    primero = nullptr;
    ultimo = nullptr;
}

void ListaBeneficios::insertar(Beneficio b) {
    NodoBeneficio* nuevo = new NodoBeneficio(b);
    if (primero == nullptr) {
        primero = nuevo;
        ultimo = nuevo;
    } else {
        ultimo->siguiente = nuevo;
        nuevo->anterior = ultimo;
        ultimo = nuevo;
    }
}