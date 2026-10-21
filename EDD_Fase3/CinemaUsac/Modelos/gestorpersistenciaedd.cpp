#include "gestorpersistenciaedd.h"
#include "../Estructuras/compresorlzw.h"
#include "gestorjson.h"
#include "../Estructuras/matrizdispersa.h"
#include <QDir>
#include <QFile>
#include <QFileInfo>

// ==========================================================
// HELPERS PRIVADOS DE RECORRIDO RECURSIVO EN RAM
// ==========================================================
static void serializarPeliculasInorden(NodoBST* nodo, QString& buffer) {
    if (nodo == nullptr) return;
    serializarPeliculasInorden(nodo->izquierdo, buffer);
    const Pelicula& p = nodo->pelicula;
    buffer += QString("PELICULA|%1|%2|%3|%4|%5|%6|%7|%8\n")
        .arg(QString::fromStdString(p.codigo))
        .arg(QString::fromStdString(p.titulo))
        .arg(QString::fromStdString(p.genero))
        .arg(p.duracion)
        .arg(QString::fromStdString(p.clasificacion))
        .arg(QString::fromStdString(p.idioma))
        .arg(QString::fromStdString(p.fecha_estreno))
        .arg(QString::fromStdString(p.fecha_fin));
    serializarPeliculasInorden(nodo->derecho, buffer);
}

static void serializarFuncionesInorden(NodoAVL* nodo, QString& buffer) {
    if (nodo == nullptr) return;
    serializarFuncionesInorden(nodo->izquierdo, buffer);
    const Funcion& f = nodo->funcion;
    buffer += QString("FUNCION|%1|%2|%3|%4|%5|%6|%7|%8|%9\n")
        .arg(QString::fromStdString(f.codigo_funcion))
        .arg(QString::fromStdString(f.pelicula))
        .arg(QString::fromStdString(f.horario))
        .arg(QString::fromStdString(f.sala))
        .arg(f.filas)
        .arg(f.columnas)
        .arg(QString::fromStdString(f.sede))
        .arg(QString::fromStdString(f.fecha))
        .arg(QString::fromStdString(f.archivo_asientos));
    serializarFuncionesInorden(nodo->derecho, buffer);
}

// ==========================================================
// SERIALIZACIÓN DIRECTA DESDE RAM (Estructura -> QString)
// ==========================================================
QString GestorPersistenciaEDD::serializarSedes(GrafoSedes* grafo) {
    if (grafo == nullptr) return "";
    QString buffer = "";

    // 1. Recorrer todos los vértices (sedes) en la lista de sedes
    NodoSede* act = grafo->getCabeza();
    while (act != nullptr) {
        const Sede& s = act->sede;
        buffer += QString("SEDE|%1|%2|%3|%4|%5\n")
            .arg(QString::fromStdString(s.codigo))
            .arg(QString::fromStdString(s.nombre))
            .arg(QString::fromStdString(s.direccion))
            .arg(s.cantidad_salas)
            .arg(QString::fromStdString(s.telefono));
        act = act->siguiente;
    }

    // 2. Recorrer aristas ponderadas (sin duplicar enlaces no dirigidos: a < b)
    act = grafo->getCabeza();
    while (act != nullptr) {
        NodoArista* ar = act->listaAristas;
        while (ar != nullptr) {
            if (act->sede.codigo < ar->codigoDestino) {
                buffer += QString("ARISTA|%1|%2|%3\n")
                    .arg(QString::fromStdString(act->sede.codigo))
                    .arg(QString::fromStdString(ar->codigoDestino))
                    .arg(ar->peso);
            }
            ar = ar->siguiente;
        }
        act = act->siguiente;
    }

    return buffer;
}

QString GestorPersistenciaEDD::serializarPeliculas(ArbolBST* bst) {
    if (bst == nullptr) return "";
    QString buffer = "";
    serializarPeliculasInorden(bst->raiz, buffer);
    return buffer;
}

QString GestorPersistenciaEDD::serializarFunciones(ArbolAVL* avl) {
    if (avl == nullptr) return "";
    QString buffer = "";
    serializarFuncionesInorden(avl->raiz, buffer);
    return buffer;
}

// ==========================================================
// DESERIALIZACIÓN DIRECTA EN RAM (QString -> Estructura)
// ==========================================================
bool GestorPersistenciaEDD::deserializarSedes(const QString& texto, GrafoSedes* grafo) {
    if (grafo == nullptr || texto.trimmed().isEmpty()) return false;

    QStringList lineas = texto.split('\n', Qt::SkipEmptyParts);
    for (const QString& linea : lineas) {
        QStringList partes = linea.trimmed().split('|');
        if (partes.size() >= 6 && partes[0] == "SEDE") {
            Sede s(
                partes[1].toStdString(),
                partes[2].toStdString(),
                partes[3].toStdString(),
                partes[4].toInt(),
                partes[5].toStdString()
            );
            if (!grafo->existeSede(s.codigo)) {
                grafo->insertarSede(s);
            }
        } else if (partes.size() >= 4 && partes[0] == "ARISTA") {
            grafo->agregarOActualizarArista(partes[1].toStdString(), partes[2].toStdString(), partes[3].toInt());
        }
    }
    return true;
}

bool GestorPersistenciaEDD::deserializarPeliculas(const QString& texto, ArbolBST* bst) {
    if (bst == nullptr || texto.trimmed().isEmpty()) return false;

    QStringList lineas = texto.split('\n', Qt::SkipEmptyParts);
    for (const QString& linea : lineas) {
        QStringList partes = linea.trimmed().split('|');
        if (partes.size() >= 9 && partes[0] == "PELICULA") {
            Pelicula p(
                partes[1].toStdString(),
                partes[2].toStdString(),
                partes[3].toStdString(),
                partes[4].toInt(),
                partes[5].toStdString(),
                partes[6].toStdString(),
                partes[7].toStdString(),
                partes[8].toStdString()
            );
            if (bst->buscar(p.codigo) == nullptr) {
                bst->insertar(p);
            }
        }
    }
    return true;
}

bool GestorPersistenciaEDD::deserializarFunciones(const QString& texto, ArbolAVL* avl) {
    if (avl == nullptr || texto.trimmed().isEmpty()) return false;

    QStringList lineas = texto.split('\n', Qt::SkipEmptyParts);
    for (const QString& linea : lineas) {
        QStringList partes = linea.trimmed().split('|');
        if (partes.size() >= 10 && partes[0] == "FUNCION") {
            Funcion f(
                partes[1].toStdString(),
                partes[2].toStdString(),
                partes[3].toStdString(),
                partes[4].toStdString(),
                partes[5].toInt(),
                partes[6].toInt(),
                partes[7].toStdString(),
                partes[8].toStdString()
            );
            f.archivo_asientos = partes[9].toStdString();

            if (avl->buscar(f.codigo_funcion) == nullptr) {
                avl->insertar(f);

                // Asegurar persistencia de la sala en disco si aún no existe
                QString rutaSala = QDir::current().absoluteFilePath(QString::fromStdString(f.archivo_asientos));
                if (!QFile::exists(rutaSala)) {
                    MatrizDispersa matrizVacia;
                    matrizVacia.crearFuncion(f.filas, f.columnas);
                    GestorJSON::persistirMatrizFuncion(f, &matrizVacia);
                }
            }
        }
    }
    return true;
}

// ==========================================================
// OPERACIONES DE ALTO NIVEL (Guardar y Cargar .edd)
// ==========================================================
bool GestorPersistenciaEDD::existenArchivosEDD(const QString& dirBase) {
    QDir dir(dirBase);
    return dir.exists("sedes.edd") && dir.exists("peliculas.edd") && dir.exists("funciones.edd");
}

bool GestorPersistenciaEDD::guardarEstadoCompleto(const QString& dirBase, GrafoSedes* grafo, ArbolBST* bst, ArbolAVL* avl, QString& reporteResumen) {
    QDir dir(dirBase);
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    // 1. Serializar estructuras directamente en memoria (sin archivos intermedios)
    QString txtSedes = serializarSedes(grafo);
    QString txtPelis = serializarPeliculas(bst);
    QString txtFuncs = serializarFunciones(avl);

    // 2. Comprimir con LZW y guardar archivos .edd
    QString rutaSedes = dir.absoluteFilePath("sedes.edd");
    QString rutaPelis = dir.absoluteFilePath("peliculas.edd");
    QString rutaFuncs = dir.absoluteFilePath("funciones.edd");

    bool okSedes = CompresorLZW::guardarArchivoEDD(rutaSedes, txtSedes);
    bool okPelis = CompresorLZW::guardarArchivoEDD(rutaPelis, txtPelis);
    bool okFuncs = CompresorLZW::guardarArchivoEDD(rutaFuncs, txtFuncs);

    if (!okSedes || !okPelis || !okFuncs) {
        reporteResumen = "Error al escribir uno o más archivos .edd en el disco.";
        return false;
    }

    // 3. Métricas de compresión para el usuario
    QFileInfo fiSedes(rutaSedes);
    QFileInfo fiPelis(rutaPelis);
    QFileInfo fiFuncs(rutaFuncs);

    int origSedes = txtSedes.toUtf8().size();
    int compSedes = fiSedes.size();
    double ahSedes = CompresorLZW::calcularPorcentajeAhorro(origSedes, compSedes);

    int origPelis = txtPelis.toUtf8().size();
    int compPelis = fiPelis.size();
    double ahPelis = CompresorLZW::calcularPorcentajeAhorro(origPelis, compPelis);

    int origFuncs = txtFuncs.toUtf8().size();
    int compFuncs = fiFuncs.size();
    double ahFuncs = CompresorLZW::calcularPorcentajeAhorro(origFuncs, compFuncs);

    int origTotal = origSedes + origPelis + origFuncs;
    int compTotal = compSedes + compPelis + compFuncs;
    double ahTotal = CompresorLZW::calcularPorcentajeAhorro(origTotal, compTotal);

    reporteResumen = "=== PERSISTENCIA COMPRIMIDA LZW (.edd) ===\n\n";
    reporteResumen += QString("1. sedes.edd:\n   Original: %1 bytes | Comprimido: %2 bytes (Ahorro: %3%)\n")
        .arg(origSedes).arg(compSedes).arg(ahSedes, 0, 'f', 1);
    reporteResumen += QString("2. peliculas.edd:\n   Original: %1 bytes | Comprimido: %2 bytes (Ahorro: %3%)\n")
        .arg(origPelis).arg(compPelis).arg(ahPelis, 0, 'f', 1);
    reporteResumen += QString("3. funciones.edd:\n   Original: %1 bytes | Comprimido: %2 bytes (Ahorro: %3%)\n\n")
        .arg(origFuncs).arg(compFuncs).arg(ahFuncs, 0, 'f', 1);
    reporteResumen += QString("TOTAL GENERAL:\n   En memoria: %1 bytes -> En disco: %2 bytes\n   Reducción de tamaño: %3%\n\n")
        .arg(origTotal).arg(compTotal).arg(ahTotal, 0, 'f', 1);
    reporteResumen += "Estado de persistencia completado con éxito (Estructura en RAM -> LZW -> .edd).";

    return true;
}

bool GestorPersistenciaEDD::cargarEstadoCompleto(const QString& dirBase, GrafoSedes* grafo, ArbolBST* bst, ArbolAVL* avl, QString& reporteResumen) {
    QDir dir(dirBase);
    QString rutaSedes = dir.absoluteFilePath("sedes.edd");
    QString rutaPelis = dir.absoluteFilePath("peliculas.edd");
    QString rutaFuncs = dir.absoluteFilePath("funciones.edd");

    if (!QFile::exists(rutaSedes) || !QFile::exists(rutaPelis) || !QFile::exists(rutaFuncs)) {
        reporteResumen = "No se encontraron los 3 archivos de persistencia (.edd) en la carpeta.";
        return false;
    }

    bool ok1 = false, ok2 = false, ok3 = false;
    QString txtSedes = CompresorLZW::cargarArchivoEDD(rutaSedes, &ok1);
    QString txtPelis = CompresorLZW::cargarArchivoEDD(rutaPelis, &ok2);
    QString txtFuncs = CompresorLZW::cargarArchivoEDD(rutaFuncs, &ok3);

    if (!ok1 || !ok2 || !ok3) {
        reporteResumen = "Error al descomprimir los archivos .edd con el algoritmo LZW.";
        return false;
    }

    // Deserializar directamente a las estructuras en RAM
    deserializarSedes(txtSedes, grafo);
    deserializarPeliculas(txtPelis, bst);
    deserializarFunciones(txtFuncs, avl);

    // Recalcular dinámicamente las aristas del grafo según catálogo compartido
    if (grafo != nullptr && avl != nullptr) {
        grafo->recalcularAristas(avl);
    }

    reporteResumen = "Persistencia LZW restaurada exitosamente desde archivos .edd:\n";
    reporteResumen += QString("• Sedes cargadas en Grafo: %1\n").arg(grafo ? grafo->getCantidadSedes() : 0);
    reporteResumen += "• Películas y Funciones reconstruidas en Árbol BST y Árbol AVL.\n";
    reporteResumen += "• Conexiones y afinidades de catálogo recalculadas en RAM.";

    return true;
}
