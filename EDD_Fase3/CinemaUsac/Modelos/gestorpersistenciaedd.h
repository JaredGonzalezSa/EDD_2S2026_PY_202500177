#ifndef GESTORPERSISTENCIAEDD_H
#define GESTORPERSISTENCIAEDD_H

#include <QString>
#include "../Estructuras/grafosedes.h"
#include "../Estructuras/arbolbst.h"
#include "../Estructuras/arbolavl.h"

class GestorPersistenciaEDD {
public:
    // Serialización en RAM (Estructura en memoria -> QString sin archivos intermedios)
    static QString serializarSedes(GrafoSedes* grafo);
    static QString serializarPeliculas(ArbolBST* bst);
    static QString serializarFunciones(ArbolAVL* avl);

    // Deserialización en RAM (QString -> Estructura en memoria)
    static bool deserializarSedes(const QString& texto, GrafoSedes* grafo);
    static bool deserializarPeliculas(const QString& texto, ArbolBST* bst);
    static bool deserializarFunciones(const QString& texto, ArbolAVL* avl);

    // Verificación de existencia de los 3 archivos .edd en el directorio
    static bool existenArchivosEDD(const QString& dirBase);

    // Guardado completo: Estructuras en RAM -> Texto en RAM -> LZW -> sedes.edd, peliculas.edd, funciones.edd
    static bool guardarEstadoCompleto(const QString& dirBase, GrafoSedes* grafo, ArbolBST* bst, ArbolAVL* avl, QString& reporteResumen);

    // Carga completa: sedes.edd, peliculas.edd, funciones.edd -> LZW -> Texto en RAM -> Estructuras en RAM
    static bool cargarEstadoCompleto(const QString& dirBase, GrafoSedes* grafo, ArbolBST* bst, ArbolAVL* avl, QString& reporteResumen);
};

#endif // GESTORPERSISTENCIAEDD_H
