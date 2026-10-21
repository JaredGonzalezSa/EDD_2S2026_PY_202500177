#ifndef ARBOLAVL_H
#define ARBOLAVL_H

#include "nodoavl.h"
#include <iostream>

using namespace std;
#include <QStringList>

class ArbolAVL {
private:
    int altura(NodoAVL* N);
    int maximo(int a, int b);
    int obtenerBalance(NodoAVL* N);

    // Rotaciones de balanceo
    NodoAVL* rotacionDerecha(NodoAVL* y);
    NodoAVL* rotacionIzquierda(NodoAVL* x);

    // Inserción y eliminación
    NodoAVL* insertarRecursivo(NodoAVL* nodo, Funcion f);
    NodoAVL* eliminarRecursivo(NodoAVL* nodo, string codigo_funcion);
    NodoAVL* encontrarMinimo(NodoAVL* nodo);

    void obtenerFuncionesPorPeliculaRecursivo(NodoAVL* nodo, string codPeli, QStringList& lista);
    void obtenerFuncionesPorSedeRecursivo(NodoAVL* nodo, string codSede, QList<Funcion>& lista);
    void obtenerSedesPorPeliculaRecursivo(NodoAVL* nodo, string codPeli, QStringList& listaSedes);
    void obtenerFuncionesPorPeliculaYSedeRecursivo(NodoAVL* nodo, string codPeli, string codSede, QList<Funcion>& lista);

public:
    NodoAVL* raiz;
    ArbolAVL();

    void insertar(Funcion f);
    void eliminar(string codigo_funcion);
    NodoAVL* buscar(string codigo_funcion);
    
    void obtenerFuncionesPorPelicula(string codPeli, QStringList& lista);
    void obtenerFuncionesPorSede(string codSede, QList<Funcion>& lista);
    void obtenerSedesPorPelicula(string codPeli, QStringList& listaSedes);
    void obtenerFuncionesPorPeliculaYSede(string codPeli, string codSede, QList<Funcion>& lista);
    
    void obtenerTodasLasFunciones(QStringList& lista);
    void obtenerTodasLasFuncionesRecursivo(NodoAVL* nodo, QStringList& lista);
};

#endif // ARBOLAVL_H