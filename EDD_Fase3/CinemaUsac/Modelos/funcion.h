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
    string sede;             // Codigo de la sede (ej. S001)
    string fecha;            // Fecha de la función (ej. 2026-02-15)
    string archivo_asientos; // Se autogenerará como "F001_funcion.json"

    Funcion();
    Funcion(string cod, string peli, string hor, string sal, int f, int c, string sec = "", string fec = "");
};

#endif // FUNCION_H