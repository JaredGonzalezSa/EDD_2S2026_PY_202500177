#include "sede.h"

Sede::Sede() {
    codigo = "";
    nombre = "";
    direccion = "";
    cantidad_salas = 0;
    telefono = "";
}

Sede::Sede(string cod, string nom, string dir, int salas, string tel) {
    codigo = cod;
    nombre = nom;
    direccion = dir;
    cantidad_salas = salas;
    telefono = tel;
}
