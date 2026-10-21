#ifndef RESERVA_H
#define RESERVA_H

#include <string>
using namespace std;

class Reserva {
public:
    string codigo_reserva;
    string codigo_funcion;
    int fila;
    int columna;
    string fecha_reserva;

    Reserva();
    Reserva(string cod_res, string cod_fun, int f, int c, string fecha);
};

#endif // RESERVA_H