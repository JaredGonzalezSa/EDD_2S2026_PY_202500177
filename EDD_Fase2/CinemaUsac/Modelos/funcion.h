#ifndef FUNCION_H
#define FUNCION_H

#include <string>
using namespace std;

class Funcion {
public:
    string codigo_funcion;
    string pelicula; // El codigo de la película a la que pertenece
    string horario;
    string sala;
    int filas;
    int columnas;
    string archivo_asientos; // Se autogenerará como "F001_funcion.json"

    Funcion();
    Funcion(string cod, string peli, string hor, string sal, int f, int c);
};

#endif // FUNCION_H