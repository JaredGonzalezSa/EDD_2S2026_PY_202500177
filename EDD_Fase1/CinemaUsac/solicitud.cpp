#include "solicitud.h"

Solicitud::Solicitud() {
    id = 0;
    nombre = "";
    telefono = "";
    tipo = "";
    descripcion = "";
    fecha = "";
    estado = "Pendiente";
}

Solicitud::Solicitud(int _id, string nom, string tel, string tip, string desc, string fec, string est) {
    id = _id;
    nombre = nom;
    telefono = tel;
    tipo = tip;
    descripcion = desc;
    fecha = fec;
    estado = est;
}