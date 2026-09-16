#include "funcion.h"

Funcion::Funcion() {
    codigo_funcion = "";
    pelicula = "";
    horario = "";
    sala = "";
    filas = 0;
    columnas = 0;
    archivo_asientos = "";
}

Funcion::Funcion(string cod, string peli, string hor, string sal, int f, int c) {
    codigo_funcion = cod;
    pelicula = peli;
    horario = hor;
    sala = sal;
    filas = f;
    columnas = c;
    archivo_asientos = cod + "_funcion.json"; // Generación automática del archivo exigido
}