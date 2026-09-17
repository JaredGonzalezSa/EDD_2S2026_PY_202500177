#ifndef ARBOLB_H
#define ARBOLB_H

#include "nodob.h"
#include <iostream>
#include <QJsonArray>
#include <QJsonObject>
class TablaHash; // Forward declaration

using namespace std;

class ArbolB {
private:
    void dividirHijo(int i, NodoB* y, NodoB* padre_x);
    void insertarNoLleno(NodoB* x, Cliente k);
    Cliente* buscarRecursivo(NodoB* nodo, string id);

public:
    NodoB* raiz;
    long long maxIdGenerado; // NUEVO: Para llevar control preciso del ID
    ArbolB();

    void insertar(Cliente k);
    Cliente* buscar(string id); // Retornará el puntero al cliente si existe

    Cliente* buscarPorCorreo(string correo);
    Cliente* buscarPorCorreoRecursivo(NodoB* nodo, string correo);
    string obtenerSiguienteID();
    void obtenerTodosLosClientes(NodoB* nodo, QJsonArray& arreglo, TablaHash* hash);
};

#endif // ARBOLB_H