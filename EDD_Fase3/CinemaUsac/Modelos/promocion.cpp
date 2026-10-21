#include "promocion.h"

Promocion::Promocion() {
    codigo = "";
    nombre = "";
    vigencia = "";
    dias = "";
    beneficios = new ListaBeneficios();
}

Promocion::Promocion(string cod, string nom, string vig, string d) {
    codigo = cod;
    nombre = nom;
    vigencia = vig;
    dias = d;
    beneficios = new ListaBeneficios();
}