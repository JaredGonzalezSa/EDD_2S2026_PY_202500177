#ifndef MATRIZDISPERSA_H
#define MATRIZDISPERSA_H

#include "nodomatriz.h"
#include <iostream>

using namespace std;

class MatrizDispersa {
public:
    NodoMatriz* raiz;
    int totalFilas;
    int totalColumnas;

    MatrizDispersa();

    void crearFuncion(int filas, int columnas);

    // Métodos internos para cabeceras
    NodoMatriz* buscarFila(int f);
    NodoMatriz* buscarColumna(int c);
    NodoMatriz* crearFila(int f);
    NodoMatriz* crearColumna(int c);

    // Métodos principales de reserva
    void reservar(int f, int c, string cliente);
    void cancelar(int f, int c);
    void verificaEspacio(int f, int c);
    void eliminarFuncion(); // NUEVO: Para borrar toda la sala
};

#endif // MATRIZDISPERSA_H