#include "listasolicitudes.h"

ListaSolicitudes::ListaSolicitudes() {
    primero = nullptr;
    ultimo = nullptr;
    contador_id = 1; // El autogenerado inicia en 1
}

void ListaSolicitudes::registrarSolicitud(string nom, string tel, string tip, string desc, string fec) {
    // Autogeneramos el ID y lo instanciamos con estado "Pendiente"
    Solicitud nuevaSolicitud(contador_id, nom, tel, tip, desc, fec, "Pendiente");
    NodoSolicitud* nuevoNodo = new NodoSolicitud(nuevaSolicitud);
    contador_id++;

    if (primero == nullptr) {
        // La lista está vacía, el nodo se apunta a sí mismo
        primero = nuevoNodo;
        ultimo = nuevoNodo;
        primero->siguiente = primero;
        primero->anterior = primero;
    } else {
        // Inserción al final manteniendo la circularidad
        ultimo->siguiente = nuevoNodo;
        nuevoNodo->anterior = ultimo;
        nuevoNodo->siguiente = primero;
        primero->anterior = nuevoNodo;
        ultimo = nuevoNodo;
    }
}

void ListaSolicitudes::mostrarPendientes() {
    if (primero == nullptr) {
        cout << "No hay solicitudes en el sistema." << endl;
        return;
    }

    NodoSolicitud* actual = primero;
    do {
        if (actual->solicitud.estado == "Pendiente") {
            cout << "ID: " << actual->solicitud.id << " | Cliente: " << actual->solicitud.nombre << " | Tipo: " << actual->solicitud.tipo << endl;
        }
        actual = actual->siguiente;
    } while (actual != primero); // Rompe el ciclo cuando vuelve a dar la vuelta completa
}