#ifndef ARBOLB_H
#define ARBOLB_H

#include "nodob.h"
#include <iostream>

using namespace std;

class ArbolB {
private:
    void dividirHijo(int i, NodoB* y, NodoB* padre_x);
    void insertarNoLleno(NodoB* x, Cliente k);
    Cliente* buscarRecursivo(NodoB* nodo, string id);

public:
    NodoB* raiz;
    ArbolB();

    void insertar(Cliente k);
    Cliente* buscar(string id); // Retornará el puntero al cliente si existe
};

#endif // ARBOLB_H