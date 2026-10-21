#include "nodosolicitud.h"

NodoSolicitud::NodoSolicitud(Solicitud s) {
    solicitud = s;
    siguiente = nullptr;
    anterior = nullptr;
}