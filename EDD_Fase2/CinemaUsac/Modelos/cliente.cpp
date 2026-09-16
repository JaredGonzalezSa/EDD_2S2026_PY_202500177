#include "cliente.h"

Cliente::Cliente() {
    id = "";
    nombre = "";
    correo = "";
    telefono = "";
    password = "";
    tipo = "cliente";
}

Cliente::Cliente(string _id, string _nombre, string _correo, string _telefono, string _password, string _tipo) {
    id = _id;
    nombre = _nombre;
    correo = _correo;
    telefono = _telefono;
    password = _password;
    tipo = _tipo;
    cantidad_reservas = 0;
}