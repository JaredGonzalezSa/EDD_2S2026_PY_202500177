#include "funcion.h"

Funcion::Funcion() {
    codigo_funcion = "";
    pelicula = "";
    horario = "";
    sala = "";
    filas = 0;
    columnas = 0;
    sede = "";
    fecha = "";
    archivo_asientos = "";
}

Funcion::Funcion(string cod, string peli, string hor, string sal, int f, int c, string sec, string fec) {
    codigo_funcion = cod;
    pelicula = peli;
    horario = hor;
    sala = sal;
    filas = f;
    columnas = c;
    sede = sec;
    fecha = fec;
    archivo_asientos = cod + "_funcion.json"; // Generación automática del archivo exigido
}