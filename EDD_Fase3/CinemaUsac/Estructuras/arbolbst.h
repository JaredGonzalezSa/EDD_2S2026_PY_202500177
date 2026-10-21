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

    NodoBST* eliminarRecursivo(NodoBST* nodo, string codigo); // NUEVO
    NodoBST* encontrarMinimo(NodoBST* nodo); // NUEVO

public:
    NodoBST* raiz;
    ArbolBST();

    // Métodos públicos
    void insertar(Pelicula p);
    void mostrarInorden();
    void cargarDesdeCSV(string ruta);
    void eliminar(string codigo); // NUEVO
    NodoBST* buscar(string codigo);
    NodoBST* buscarRecursivo(NodoBST* nodo, string codigo);
    
    NodoBST* buscarPorNombre(string nombre);
    NodoBST* buscarPorNombreRecursivo(NodoBST* nodo, string nombre);
};

#endif // ARBOLBST_H