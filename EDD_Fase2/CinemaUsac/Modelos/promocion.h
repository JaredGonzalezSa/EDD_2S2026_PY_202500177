#ifndef PROMOCION_H
#define PROMOCION_H

#include <string>
#include "../Estructuras/listabeneficios.h"

using namespace std;

class Promocion {
public:
    string codigo;
    string nombre;
    string vigencia;
    string dias;
    ListaBeneficios* beneficios; // Puntero a la sub-lista

    Promocion();
    Promocion(string cod, string nom, string vig, string d);
};

#endif // PROMOCION_H