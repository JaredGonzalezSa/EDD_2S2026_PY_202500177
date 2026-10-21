#include "matrizdispersa.h"

MatrizDispersa::MatrizDispersa() {
    raiz = new NodoMatriz(0, 0, "RAIZ");
    totalFilas = 0;
    totalColumnas = 0;
}

void MatrizDispersa::crearFuncion(int filas, int columnas) {
    // Como en la Fase 1 solo hay 1 función a la vez, si creamos otra, reiniciamos la raíz
    raiz = new NodoMatriz(0, 0, "RAIZ");
    totalFilas = filas;
    totalColumnas = columnas;
    cout << "Funcion creada con exito (" << filas << "x" << columnas << ")" << endl;
}

NodoMatriz* MatrizDispersa::buscarFila(int f) {
    NodoMatriz* aux = raiz->abajo;
    while(aux != nullptr) {
        if(aux->fila == f) return aux;
        aux = aux->abajo;
    }
    return nullptr;
}

NodoMatriz* MatrizDispersa::buscarColumna(int c) {
    NodoMatriz* aux = raiz->derecha;
    while(aux != nullptr) {
        if(aux->columna == c) return aux;
        aux = aux->derecha;
    }
    return nullptr;
}

NodoMatriz* MatrizDispersa::crearFila(int f) {
    NodoMatriz* nodoFila = buscarFila(f);
    if(nodoFila != nullptr) return nodoFila;

    NodoMatriz* nuevo = new NodoMatriz(f, 0, "FILA");
    NodoMatriz* aux = raiz;

    while(aux->abajo != nullptr && aux->abajo->fila < f) {
        aux = aux->abajo;
    }

    nuevo->abajo = aux->abajo;
    if(aux->abajo != nullptr) aux->abajo->arriba = nuevo;
    nuevo->arriba = aux;
    aux->abajo = nuevo;

    return nuevo;
}

NodoMatriz* MatrizDispersa::crearColumna(int c) {
    NodoMatriz* nodoCol = buscarColumna(c);
    if(nodoCol != nullptr) return nodoCol;

    NodoMatriz* nuevo = new NodoMatriz(0, c, "COL");
    NodoMatriz* aux = raiz;

    while(aux->derecha != nullptr && aux->derecha->columna < c) {
        aux = aux->derecha;
    }

    nuevo->derecha = aux->derecha;
    if(aux->derecha != nullptr) aux->derecha->izquierda = nuevo;
    nuevo->izquierda = aux;
    aux->derecha = nuevo;

    return nuevo;
}

void MatrizDispersa::reservar(int f, int c, string cliente) {
    // Validar dimensiones
    if (f > totalFilas || c > totalColumnas || f <= 0 || c <= 0) {
        cout << "Error: Asiento fuera de los limites de la sala." << endl;
        return;
    }

    NodoMatriz* nodoFila = crearFila(f);
    NodoMatriz* nodoCol = crearColumna(c);

    // Verificar si el asiento ya existe (ya está reservado)
    NodoMatriz* aux = nodoFila->derecha;
    while(aux != nullptr) {
        if(aux->columna == c) {
            cout << "El asiento ya esta ocupado por: " << aux->cliente << endl;
            return;
        }
        aux = aux->derecha;
    }

    // Si no existe, creamos el asiento y lo enlazamos
    NodoMatriz* nuevo = new NodoMatriz(f, c, cliente);

    // 1. Enlazar horizontalmente (Fila)
    aux = nodoFila;
    while(aux->derecha != nullptr && aux->derecha->columna < c) {
        aux = aux->derecha;
    }
    nuevo->derecha = aux->derecha;
    if(aux->derecha != nullptr) aux->derecha->izquierda = nuevo;
    nuevo->izquierda = aux;
    aux->derecha = nuevo;

    // 2. Enlazar verticalmente (Columna)
    aux = nodoCol;
    while(aux->abajo != nullptr && aux->abajo->fila < f) {
        aux = aux->abajo;
    }
    nuevo->abajo = aux->abajo;
    if(aux->abajo != nullptr) aux->abajo->arriba = nuevo;
    nuevo->arriba = aux;
    aux->abajo = nuevo;

    cout << "Reserva confirmada para " << cliente << " en Asiento [" << f << "][" << c << "]" << endl;
}

void MatrizDispersa::cancelar(int f, int c) {
    NodoMatriz* nodoFila = buscarFila(f);
    if(nodoFila == nullptr) {
        cout << "No hay reservas en esta fila." << endl;
        return;
    }

    NodoMatriz* aux = nodoFila->derecha;
    while(aux != nullptr) {
        if(aux->columna == c) {
            // Desconectar horizontalmente
            aux->izquierda->derecha = aux->derecha;
            if(aux->derecha != nullptr) aux->derecha->izquierda = aux->izquierda;

            // Desconectar verticalmente
            aux->arriba->abajo = aux->abajo;
            if(aux->abajo != nullptr) aux->abajo->arriba = aux->arriba;

            delete aux;
            cout << "Reserva del asiento [" << f << "][" << c << "] cancelada correctamente." << endl;
            return;
        }
        aux = aux->derecha;
    }
    cout << "El asiento indicado esta libre, no hay reserva que cancelar." << endl;
}
void MatrizDispersa::eliminarFuncion() {
    // Al reasignar la raíz, "borramos" la función activa para esta Fase 1
    raiz = new NodoMatriz(0, 0, "RAIZ");
    totalFilas = 0;
    totalColumnas = 0;
    cout << "La funcion y sala han sido eliminadas." << endl;
}

void MatrizDispersa::verificaEspacio(int f, int c) {
    // Verificar si el asiento ya existe (ya está reservado)
    NodoMatriz* nodoFila = crearFila(f);
    NodoMatriz* aux = nodoFila->derecha;
    while(aux != nullptr) {
        if(aux->columna == c) {
            cout << "El asiento ya esta ocupado por: " << aux->cliente << endl;
            return;
        }
        aux = aux->derecha;
    }
}


