#include "reserva.h"

Reserva::Reserva() {
    codigo_reserva = "";
    codigo_funcion = "";
    fila = 0;
    columna = 0;
    fecha_reserva = "";
}

Reserva::Reserva(string cod_res, string cod_fun, int f, int c, string fecha) {
    codigo_reserva = cod_res;
    codigo_funcion = cod_fun;
    fila = f;
    columna = c;
    fecha_reserva = fecha;
}