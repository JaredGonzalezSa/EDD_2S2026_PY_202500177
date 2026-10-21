#ifndef BENEFICIO_H
#define BENEFICIO_H

#include <string>

using namespace std;

class Beneficio {
public:
    string tipo;
    string descripcion;
    string valor; // Ej: "5%", "10%", "NA"

    Beneficio();
    Beneficio(string t, string d, string v);
};

#endif // BENEFICIO_H