#ifndef NODOSOLICITUD_H
#define NODOSOLICITUD_H

#include "solicitud.h"

class NodoSolicitud {
public:
    Solicitud solicitud;
    NodoSolicitud* siguiente;
    NodoSolicitud* anterior;

    NodoSolicitud(Solicitud s);
};

#endif // NODOSOLICITUD_H