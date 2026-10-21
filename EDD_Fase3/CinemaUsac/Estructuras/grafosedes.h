#ifndef GRAFOSEDES_H
#define GRAFOSEDES_H

#include <string>
#include <QString>
#include <QStringList>
#include <QList>
#include "../Modelos/sede.h"
#include "arbolavl.h"

using namespace std;

// Nodo para la Lista de Adyacencia (Arista Ponderada)
struct NodoArista {
    string codigoDestino;
    int peso; // Cantidad de películas en común
    NodoArista* siguiente;

    NodoArista(string dest, int p) : codigoDestino(dest), peso(p), siguiente(nullptr) {}
};

// Nodo Vértice del Grafo (Sede)
struct NodoSede {
    Sede sede;
    NodoArista* listaAristas; // Puntero a la cabeza de sus aristas
    NodoSede* siguiente;      // Lista enlazada de sedes

    NodoSede(Sede s) : sede(s), listaAristas(nullptr), siguiente(nullptr) {}
};

class GrafoSedes {
private:
    NodoSede* cabeza;
    int cantidadSedes;

    void eliminarAristasDeSede(NodoSede* nodo);

public:
    GrafoSedes();
    ~GrafoSedes();

    // Gestión de Vértices (Sedes)
    bool insertarSede(Sede s);
    bool existeSede(string codigo);
    NodoSede* buscarSede(string codigo);
    bool editarSede(string codigo, string nuevoNombre, string nuevaDir, int nuevasSalas, string nuevoTel);
    bool eliminarSede(string codigo);

    // Gestión de Aristas
    void agregarOActualizarArista(string origen, string destino, int peso);
    void eliminarArista(string origen, string destino);
    void limpiarTodasLasAristas();

    // Recálculo dinámico según catálogo de películas compartidas
    void recalcularAristas(ArbolAVL* arbolFunciones);

    // Algoritmos de consulta
    string buscarCaminoMasCortoBFS(string origen, string destino, int& saltos);
    QStringList obtenerRankingAristas();
    QStringList obtenerSedesSimilares(string codigoSede);

    // Reportes Graphviz
    string generarDotGrafo();
    string generarDotListaAdyacencia();

    // Listados auxiliares
    void obtenerTodasLasSedes(QList<Sede>& lista);
    int getCantidadSedes();
    NodoSede* getCabeza();
};

#endif // GRAFOSEDES_H
