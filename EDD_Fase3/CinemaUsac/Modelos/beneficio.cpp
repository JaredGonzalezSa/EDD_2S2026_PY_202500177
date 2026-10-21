#include "beneficio.h"

Beneficio::Beneficio() {
    tipo = "";
    descripcion = "";
    valor = "";
}

Beneficio::Beneficio(string t, string d, string v) {
    tipo = t;
    descripcion = d;
    valor = v;
}