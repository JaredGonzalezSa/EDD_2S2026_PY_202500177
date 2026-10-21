#ifndef SEDE_H
#define SEDE_H

#include <string>
using namespace std;

class Sede {
public:
    string codigo;
    string nombre;
    string direccion;
    int cantidad_salas;
    string telefono;

    Sede();
    Sede(string cod, string nom, string dir, int salas, string tel);
};

#endif // SEDE_H
