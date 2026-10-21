#ifndef PELICULA_H
#define PELICULA_H

#include <string>

using namespace std;

class Pelicula {
public:
    string codigo;
    string titulo;
    string genero;
    int duracion;
    string clasificacion;
    string idioma;
    string fecha_estreno;
    string fecha_fin;

    // Constructores
    Pelicula();
    Pelicula(string cod, string tit, string gen, int dur, string clasif, string idio, string f_estreno, string f_fin);
};

#endif // PELICULA_H