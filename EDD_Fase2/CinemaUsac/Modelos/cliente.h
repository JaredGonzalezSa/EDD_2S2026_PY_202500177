#ifndef CLIENTE_H
#define CLIENTE_H

#include <string>
using namespace std;

class Cliente {
public:
    string id;
    string nombre;
    string correo;
    string telefono;
    string password;
    string tipo; // "cliente" o "admin"

    Cliente();
    Cliente(string _id, string _nombre, string _correo, string _telefono, string _password, string _tipo);
};

#endif // CLIENTE_H