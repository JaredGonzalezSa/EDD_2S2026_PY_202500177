#ifndef ARBOLBST_H
#define ARBOLBST_H

#include "nodobst.h"
#include <iostream>
#include <fstream>
#include <sstream>

using namespace std;

class ArbolBST {
private:
    // Métodos recursivos privados
    NodoBST* insertarRecursivo(NodoBST* nodo, Pelicula p);
    void inordenRecursivo(NodoBST* nodo);

public:
    NodoBST* raiz;
    ArbolBST();

    // Métodos públicos
    void insertar(Pelicula p);
    void mostrarInorden();
    void cargarDesdeCSV(string ruta);
};

#endif // ARBOLBST_H