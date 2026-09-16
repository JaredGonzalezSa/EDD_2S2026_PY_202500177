#include "nodomatriz.h"

NodoMatriz::NodoMatriz(int f, int c, string cli) {
    fila = f;
    columna = c;
    cliente = cli;

    arriba = nullptr;
    abajo = nullptr;
    izquierda = nullptr;
    derecha = nullptr;
}