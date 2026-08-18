#include "pelicula.h"

// Constructor por defecto
Pelicula::Pelicula() {
    codigo = "";
    titulo = "";
    genero = "";
    duracion = 0;
    clasificacion = "";
    idioma = "";
    fecha_estreno = "";
    fecha_fin = "";
}

// Constructor parametrizado
Pelicula::Pelicula(string cod, string tit, string gen, int dur, string clasif, string idio, string f_estreno, string f_fin) {
    codigo = cod;
    titulo = tit;
    genero = gen;
    duracion = dur;
    clasificacion = clasif;
    idioma = idio;
    fecha_estreno = f_estreno;
    fecha_fin = f_fin;
}