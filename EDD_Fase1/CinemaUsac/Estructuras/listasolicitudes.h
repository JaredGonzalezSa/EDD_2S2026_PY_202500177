#ifndef LISTASOLICITUDES_H
#define LISTASOLICITUDES_H

#include "nodosolicitud.h"
#include <iostream>

using namespace std;

class ListaSolicitudes {
private:
    NodoSolicitud* primero;
    NodoSolicitud* ultimo;
    int contador_id; // Para autogenerar el número de solicitud

public:
    ListaSolicitudes();

    void registrarSolicitud(string nom, string tel, string tip, string desc, string fec);
    void mostrarPendientes();
};

#endif // LISTASOLICITUDES_H