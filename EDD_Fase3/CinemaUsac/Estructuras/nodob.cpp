#include "nodob.h"

NodoB::NodoB(bool es_hoja) {
    hoja = es_hoja;
    n = 0; // Inicia vacío

    // Inicializamos los punteros de los hijos en nulo (seguridad de memoria)
    for (int i = 0; i < 4; i++) {
        hijos[i] = nullptr;
    }
}