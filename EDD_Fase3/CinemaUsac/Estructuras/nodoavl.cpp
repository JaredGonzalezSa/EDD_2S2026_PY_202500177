#include "nodoavl.h"

NodoAVL::NodoAVL(Funcion f) {
    funcion = f;
    altura = 1; // Un nodo hoja siempre inicia con altura 1
    izquierdo = nullptr;
    derecho = nullptr;
}