#ifndef NODOMATRIZ_H
#define NODOMATRIZ_H

#include <string>

using namespace std;

class NodoMatriz {
public:
    int fila;
    int columna;
    string cliente; // Si es cabecera dirá "FILA" o "COL", si es asiento dirá el nombre

    // 4 Punteros obligatorios de la matriz dispersa
    NodoMatriz* arriba;
    NodoMatriz* abajo;
    NodoMatriz* izquierda;
    NodoMatriz* derecha;

    // Constructor
    NodoMatriz(int f, int c, string cli);
};

#endif // NODOMATRIZ_H