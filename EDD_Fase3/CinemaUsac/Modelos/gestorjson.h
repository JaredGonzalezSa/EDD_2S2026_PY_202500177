#ifndef GESTORJSON_H
#define GESTORJSON_H

#include <QString>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QDir>
#include <QCoreApplication>
#include <QMessageBox>

// Incluimos nuestros TDAs
#include "../Estructuras/arbolbst.h"
#include "../Estructuras/arbolavl.h"
#include "../Estructuras/arbolb.h"
#include "../Estructuras/tablahash.h"
#include "../Estructuras/matrizdispersa.h"
#include "../Estructuras/grafosedes.h"
#include "../Estructuras/blockchain.h"

class GestorJSON {
public:
    // Cargas Masivas
    static bool cargarPeliculasYFunciones(QString ruta, ArbolBST* bst, ArbolAVL* avl, GrafoSedes* grafo = nullptr);
    static void persistirPeliculasYFunciones(QString ruta, ArbolBST* bst, ArbolAVL* avl, GrafoSedes* grafo = nullptr);
    static bool cargarClientesYReservas(QString ruta, ArbolB* arbolB, TablaHash* hash, Blockchain* blockchain = nullptr);
    static void persistirClientesYReservas(QString ruta, ArbolB* arbolB, TablaHash* hash);

    // Persistencia de la Matriz Dispersa por Función
    static void persistirMatrizFuncion(Funcion f, MatrizDispersa* matriz);
    static void cargarMatrizFuncion(Funcion f, MatrizDispersa* matriz);
};

#endif // GESTORJSON_H