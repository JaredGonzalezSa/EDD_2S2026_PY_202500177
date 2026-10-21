#include "tablahash.h"

TablaHash::TablaHash() {
    tamano = 101; // Usamos un número primo para reducir colisiones matemáticamente
    cantidad_reservas = 0;

    // Inicializamos el arreglo de buckets
    tabla = new NodoHash*[tamano];
    for (int i = 0; i < tamano; i++) {
        tabla[i] = nullptr;
    }
}

// Algoritmo Hash: Suma de valores ASCII de los caracteres modulo el tamaño
int TablaHash::funcionHash(string codigo) {
    int suma = 0;
    for (char c : codigo) {
        suma += c;
    }
    return suma % tamano;
}

void TablaHash::insertar(Reserva r) {
    int indice = funcionHash(r.codigo_reserva);
    NodoHash* nuevo = new NodoHash(r);

    // Resolución de colisiones por Encadenamiento
    if (tabla[indice] == nullptr) {
        // Bucket vacío, insertamos directo
        tabla[indice] = nuevo;
    } else {
        // Colisión: Insertamos al inicio de la lista enlazada del bucket
        nuevo->siguiente = tabla[indice];
        tabla[indice] = nuevo;
    }
    cantidad_reservas++;
}

Reserva* TablaHash::buscar(string codigo_reserva) {
    int indice = funcionHash(codigo_reserva);
    NodoHash* actual = tabla[indice];

    // Recorremos la lista enlazada del bucket por si hubo colisiones
    while (actual != nullptr) {
        if (actual->reserva.codigo_reserva == codigo_reserva) {
            return &(actual->reserva); // Encontrado
        }
        actual = actual->siguiente;
    }
    return nullptr; // No existe
}

void TablaHash::eliminar(string codigo_reserva) {
    int indice = funcionHash(codigo_reserva);
    NodoHash* actual = tabla[indice];
    NodoHash* anterior = nullptr;

    while (actual != nullptr) {
        if (actual->reserva.codigo_reserva == codigo_reserva) {
            if (anterior == nullptr) {
                // Era el primer elemento del bucket
                tabla[indice] = actual->siguiente;
            } else {
                // Estaba en medio o al final de la lista del bucket
                anterior->siguiente = actual->siguiente;
            }
            delete actual;
            cantidad_reservas--;
            return;
        }
        anterior = actual;
        actual = actual->siguiente;
    }
}