#include "gestorjson.h"
#include <QDate>

// ==========================================================
// 1. CARGA MASIVA DE PELÍCULAS, FUNCIONES Y SEDES (FASE 3)
// ==========================================================
bool GestorJSON::cargarPeliculasYFunciones(QString ruta, ArbolBST* bst, ArbolAVL* avl, GrafoSedes* grafo) {
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly)) return false;

    QByteArray datos = archivo.readAll();
    archivo.close();

    QJsonDocument doc = QJsonDocument::fromJson(datos);
    if (doc.isNull() || !doc.isObject()) return false;

    QJsonObject root = doc.object();
    QString erroresEncontrados = "";

    // 1. CARGA DE SEDES (FASE 3)
    if (grafo != nullptr && root.contains("sedes") && root["sedes"].isArray()) {
        QJsonArray arregloSedes = root["sedes"].toArray();
        for (int i = 0; i < arregloSedes.size(); i++) {
            QJsonObject objSede = arregloSedes[i].toObject();
            QString cod = objSede["codigo"].toString().trimmed();
            QString nom = objSede["nombre"].toString();
            QString dir = objSede["direccion"].toString();
            int salas = objSede["cantidad_salas"].toInt();
            QString tel = objSede["telefono"].toString();

            if (cod.isEmpty()) {
                erroresEncontrados += "Sede Rechazada: Código vacío\n";
                continue;
            }

            if (grafo->existeSede(cod.toStdString())) {
                erroresEncontrados += "Sede Rechazada (" + cod + "): Código ya existente en el sistema\n";
                continue;
            }

            if (salas <= 0) {
                erroresEncontrados += "Sede Rechazada (" + cod + "): Cantidad de salas inválida\n";
                continue;
            }

            Sede s(cod.toStdString(), nom.toStdString(), dir.toStdString(), salas, tel.toStdString());
            grafo->insertarSede(s);
        }
    }

    // 2. CARGA DE PELÍCULAS Y FUNCIONES
    if (root.contains("peliculas") && root["peliculas"].isArray()) {
        QJsonArray arregloPeliculas = root["peliculas"].toArray();

        for (int i = 0; i < arregloPeliculas.size(); i++) {
            QJsonObject objPeli = arregloPeliculas[i].toObject();
            
            // VALIDACIONES DE INTEGRIDAD DE PELÍCULA
            QString cod = objPeli["codigo"].toString();
            QString fEstreno = objPeli["fecha_estreno"].toString();
            QString fFin = objPeli["fecha_fin"].toString();
            int duracion = objPeli["duracion"].toInt();

            bool valido = true;
            
            // Validar código (P + 3 números)
            if (cod.length() != 4 || cod[0] != 'P') {
                erroresEncontrados += "Pelicula Rechazada: ID inválido -> " + cod + "\n";
                valido = false;
            }
            
            // Validar Duracion
            if(duracion <= 0) {
                erroresEncontrados += "Pelicula Rechazada (" + cod + "): Duración inválida\n";
                valido = false;
            }

            // Validar fechas
            QDate dateEstreno = QDate::fromString(fEstreno, "yyyy-MM-dd");
            QDate dateFin = QDate::fromString(fFin, "yyyy-MM-dd");
            if(!dateEstreno.isValid() || !dateFin.isValid()) {
                erroresEncontrados += "Pelicula Rechazada (" + cod + "): Formato de fecha inválido\n";
                valido = false;
            }

            if(!valido) continue; // Salta a la siguiente película si esta no es válida

            // Insertamos la Película en el BST
            Pelicula p(
                cod.toStdString(),
                objPeli["titulo"].toString().toStdString(),
                objPeli["genero"].toString().toStdString(),
                duracion,
                objPeli["clasificacion"].toString().toStdString(),
                objPeli["idioma"].toString().toStdString(),
                fEstreno.toStdString(),
                fFin.toStdString()
                );
            bst->insertar(p);

            // Verificamos si trae funciones y las insertamos en el AVL
            if (objPeli.contains("funciones") && objPeli["funciones"].isArray()) {
                QJsonArray arregloFunciones = objPeli["funciones"].toArray();
                for (int j = 0; j < arregloFunciones.size(); j++) {
                    QJsonObject objFunc = arregloFunciones[j].toObject();

                    QString fCod = objFunc["codigo_funcion"].toString();
                    QString fHor = objFunc["horario"].toString();
                    QString fSal = objFunc["sala"].toString();
                    int fFil = objFunc["filas"].toInt();
                    int fCol = objFunc["columnas"].toInt();
                    QString fSede = objFunc["sede"].toString().trimmed();
                    QString fFecha = objFunc["fecha"].toString().trimmed();

                    // VALIDACIÓN FASE 3: Si se especifica sede, debe existir en el grafo
                    if (grafo != nullptr && !fSede.isEmpty() && !grafo->existeSede(fSede.toStdString())) {
                        erroresEncontrados += "Funcion Rechazada (" + fCod + "): La sede '" + fSede + "' no existe en el sistema\n";
                        continue; // No insertamos funciones con sedes inexistentes
                    }

                    Funcion f(
                        fCod.toStdString(),
                        p.codigo, // Relación con la película
                        fHor.toStdString(),
                        fSal.toStdString(),
                        fFil,
                        fCol,
                        fSede.toStdString(),
                        fFecha.toStdString()
                        );
                    avl->insertar(f);

                    // La rúbrica exige crear el JSON vacío de la función al momento de insertarla
                    MatrizDispersa matrizVacia;
                    matrizVacia.crearFuncion(f.filas, f.columnas);
                    persistirMatrizFuncion(f, &matrizVacia);
                }
            }
        }

        // Recalcular el grafo ponderado según películas compartidas
        if (grafo != nullptr) {
            grafo->recalcularAristas(avl);
        }

        if(!erroresEncontrados.isEmpty()) {
            QMessageBox::warning(nullptr, "Validaciones de Carga Masiva (Películas y Sedes)", "Se encontraron las siguientes inconsistencias durante la carga:\n\n" + erroresEncontrados);
        }
        return true;
    }
    return false;
}

// Helpers locales para recursividad
static void extraerFuncionesPelicula(NodoAVL* nodo, string codPeli, QJsonArray& arregloFunciones) {
    if (nodo != nullptr) {
        extraerFuncionesPelicula(nodo->izquierdo, codPeli, arregloFunciones);
        if (nodo->funcion.pelicula == codPeli) {
            QJsonObject objF;
            objF["codigo_funcion"] = QString::fromStdString(nodo->funcion.codigo_funcion);
            objF["horario"] = QString::fromStdString(nodo->funcion.horario);
            objF["sala"] = QString::fromStdString(nodo->funcion.sala);
            objF["filas"] = nodo->funcion.filas;
            objF["columnas"] = nodo->funcion.columnas;
            objF["sede"] = QString::fromStdString(nodo->funcion.sede);
            objF["fecha"] = QString::fromStdString(nodo->funcion.fecha);
            arregloFunciones.append(objF);
        }
        extraerFuncionesPelicula(nodo->derecho, codPeli, arregloFunciones);
    }
}

static void extraerPeliculasYFunciones(NodoBST* nodo, ArbolAVL* avl, QJsonArray& arregloPelis) {
    if (nodo != nullptr) {
        extraerPeliculasYFunciones(nodo->izquierdo, avl, arregloPelis);
        
        QJsonObject objP;
        objP["codigo"] = QString::fromStdString(nodo->pelicula.codigo);
        objP["titulo"] = QString::fromStdString(nodo->pelicula.titulo);
        objP["genero"] = QString::fromStdString(nodo->pelicula.genero);
        objP["duracion"] = nodo->pelicula.duracion;
        objP["clasificacion"] = QString::fromStdString(nodo->pelicula.clasificacion);
        objP["idioma"] = QString::fromStdString(nodo->pelicula.idioma);
        objP["fecha_estreno"] = QString::fromStdString(nodo->pelicula.fecha_estreno);
        objP["fecha_fin"] = QString::fromStdString(nodo->pelicula.fecha_fin);
        
        QJsonArray arregloF;
        if(avl != nullptr && avl->raiz != nullptr) {
            extraerFuncionesPelicula(avl->raiz, nodo->pelicula.codigo, arregloF);
        }
        objP["funciones"] = arregloF;
        
        arregloPelis.append(objP);
        
        extraerPeliculasYFunciones(nodo->derecho, avl, arregloPelis);
    }
}

void GestorJSON::persistirPeliculasYFunciones(QString ruta, ArbolBST* bst, ArbolAVL* avl, GrafoSedes* grafo) {
    if (bst == nullptr) return;

    QJsonObject root;

    // Persistir Sedes si existen en el Grafo
    if (grafo != nullptr) {
        QJsonArray arregloSedes;
        NodoSede* actS = grafo->getCabeza();
        while (actS != nullptr) {
            QJsonObject objS;
            objS["codigo"] = QString::fromStdString(actS->sede.codigo);
            objS["nombre"] = QString::fromStdString(actS->sede.nombre);
            objS["direccion"] = QString::fromStdString(actS->sede.direccion);
            objS["cantidad_salas"] = actS->sede.cantidad_salas;
            objS["telefono"] = QString::fromStdString(actS->sede.telefono);
            arregloSedes.append(objS);
            actS = actS->siguiente;
        }
        root["sedes"] = arregloSedes;
    }

    QJsonArray arregloPeliculas;
    if (bst->raiz != nullptr) {
        extraerPeliculasYFunciones(bst->raiz, avl, arregloPeliculas);
    }

    root["peliculas"] = arregloPeliculas;

    QJsonDocument doc(root);
    QFile archivo(ruta);
    if (archivo.open(QIODevice::WriteOnly)) {
        archivo.write(doc.toJson());
        archivo.close();
    }
}

// ==========================================================
// 2. CARGA MASIVA DE CLIENTES Y RESERVAS
// ==========================================================
bool GestorJSON::cargarClientesYReservas(QString ruta, ArbolB* arbolB, TablaHash* hash, Blockchain* blockchain) {
    QFile archivo(ruta);
    if (!archivo.open(QIODevice::ReadOnly)) return false;

    QByteArray datos = archivo.readAll();
    archivo.close();

    QJsonDocument doc = QJsonDocument::fromJson(datos);
    if (doc.isNull() || !doc.isObject()) return false;

    QJsonObject root = doc.object();
    if (root.contains("clientes") && root["clientes"].isArray()) {
        QJsonArray arregloClientes = root["clientes"].toArray();

        for (int i = 0; i < arregloClientes.size(); i++) {
            QJsonObject objCliente = arregloClientes[i].toObject();

            Cliente c(
                objCliente["id"].toString().toStdString(),
                objCliente["nombre"].toString().toStdString(),
                objCliente["correo"].toString().toStdString(),
                objCliente["telefono"].toString().toStdString(),
                objCliente["password"].toString().toStdString(),
                objCliente["tipo"].toString().toStdString()
                );

            // Verificamos si trae reservas, las metemos a la Tabla Hash y asignamos el código al cliente
            if (objCliente.contains("reservas") && objCliente["reservas"].isArray()) {
                QJsonArray arregloReservas = objCliente["reservas"].toArray();
                for (int j = 0; j < arregloReservas.size(); j++) {
                    QJsonObject objRes = arregloReservas[j].toObject();

                    Reserva r(
                        objRes["codigo_reserva"].toString().toStdString(),
                        objRes["codigo_funcion"].toString().toStdString(),
                        objRes["fila"].toInt(),
                        objRes["columna"].toInt(),
                        objRes["fecha_reserva"].toString().toStdString()
                        );

                    // Inserción segura a la Tabla Hash (evita duplicados si ya existía)
                    if (hash != nullptr && hash->buscar(r.codigo_reserva) == nullptr) {
                        hash->insertar(r);
                    }

                    // Actualizar el archivo F00X_funcion.json de la función (evitando duplicar asientos)
                    QString rutaFunc = QCoreApplication::applicationDirPath() + "/" + QString::fromStdString(r.codigo_funcion) + "_funcion.json";
                    QFile fileFunc(rutaFunc);
                    if (fileFunc.open(QIODevice::ReadWrite)) {
                        QByteArray dataFunc = fileFunc.readAll();
                        QJsonDocument docFunc = QJsonDocument::fromJson(dataFunc);
                        if (docFunc.isObject()) {
                            QJsonObject rootFunc = docFunc.object();
                            QJsonArray asientos = rootFunc["asientos_ocupados"].toArray();
                            
                            bool yaOcupado = false;
                            for (int k = 0; k < asientos.size(); k++) {
                                QJsonObject aObj = asientos[k].toObject();
                                if (aObj["fila"].toInt() == r.fila && aObj["columna"].toInt() == r.columna) {
                                    yaOcupado = true;
                                    break;
                                }
                            }
                            if (!yaOcupado) {
                                QJsonObject nuevoAsiento;
                                nuevoAsiento["fila"] = r.fila;
                                nuevoAsiento["columna"] = r.columna;
                                nuevoAsiento["codigo_reserva"] = QString::fromStdString(r.codigo_reserva);
                                
                                asientos.append(nuevoAsiento);
                                rootFunc["asientos_ocupados"] = asientos;
                                
                                fileFunc.resize(0);
                                fileFunc.write(QJsonDocument(rootFunc).toJson());
                            }
                        }
                        fileFunc.close();
                    }

                    // ---> ENLACE RELACIONAL: Guardamos la referencia en el cliente <---
                    bool yaEnCliente = false;
                    for (int crIdx = 0; crIdx < c.cantidad_reservas; crIdx++) {
                        if (c.codigos_reservas[crIdx] == r.codigo_reserva) {
                            yaEnCliente = true;
                            break;
                        }
                    }
                    if (!yaEnCliente && c.cantidad_reservas < 100) {
                        c.codigos_reservas[c.cantidad_reservas] = r.codigo_reserva;
                        c.cantidad_reservas++;
                    }

                    // ---> INTEGRACIÓN BLOCKCHAIN (Opción A: Verificación + Estrategia 1: Autominado cada 4) <---
                    if (blockchain != nullptr) {
                        Transaccion txTmp;
                        int idxTmp = -1;
                        string hashTmp = "";
                        string codTx = "TX-" + r.codigo_reserva;

                        // Comprobar que NO exista ya en la Blockchain (ni en bloques minados ni en cola pendiente)
                        if (!blockchain->buscarTransaccion(r.codigo_reserva, txTmp, idxTmp, hashTmp) &&
                            !blockchain->buscarTransaccion(codTx, txTmp, idxTmp, hashTmp)) {
                            
                            Transaccion nuevaTx(
                                codTx,
                                r.codigo_reserva,
                                c.id,
                                r.codigo_funcion,
                                r.fila,
                                r.columna,
                                45.0,
                                "Tarjeta",
                                r.fecha_reserva
                            );
                            blockchain->encolarTransaccion(nuevaTx);

                            // Estrategia 1: Cada 4 transacciones se auto-mina un bloque
                            if (blockchain->getCantidadPendientes() >= 4) {
                                blockchain->generarNuevoBloque();
                            }
                        }
                    }
                }
            }

            // Insertar o actualizar cliente en el Árbol B
            if (arbolB != nullptr) {
                Cliente* existente = arbolB->buscar(c.id);
                if (existente == nullptr) {
                    arbolB->insertar(c);
                } else {
                    for (int crIdx = 0; crIdx < c.cantidad_reservas; crIdx++) {
                        string codR = c.codigos_reservas[crIdx];
                        bool tieneR = false;
                        for (int k = 0; k < existente->cantidad_reservas; k++) {
                            if (existente->codigos_reservas[k] == codR) {
                                tieneR = true;
                                break;
                            }
                        }
                        if (!tieneR && existente->cantidad_reservas < 100) {
                            existente->codigos_reservas[existente->cantidad_reservas] = codR;
                            existente->cantidad_reservas++;
                        }
                    }
                }
            }
        }
        return true;
    }
    return false;
}

void GestorJSON::persistirClientesYReservas(QString ruta, ArbolB* arbolB, TablaHash* hash) {
    if (arbolB == nullptr || hash == nullptr) return;

    QJsonObject root;
    QJsonArray arregloClientes;

    // Llamamos al método recursivo del Árbol B para que llene el arreglo
    arbolB->obtenerTodosLosClientes(arbolB->raiz, arregloClientes, hash);

    root["clientes"] = arregloClientes;

    QJsonDocument doc(root);
    QFile archivo(ruta);
    if (archivo.open(QIODevice::WriteOnly)) {
        archivo.write(doc.toJson());
        archivo.close();
    }
}
// ==========================================================
// 3. GUARDAR EL ESTADO DE LA MATRIZ (PERSISTENCIA)
// ==========================================================
void GestorJSON::persistirMatrizFuncion(Funcion f, MatrizDispersa* matriz) {
    QString ruta = QCoreApplication::applicationDirPath() + "/" + QString::fromStdString(f.archivo_asientos);

    QJsonObject root;
    root["codigo_funcion"] = QString::fromStdString(f.codigo_funcion);

    QJsonArray asientosOcupados;

    // Recorremos la Matriz Dispersa para extraer los nodos ocupados
    if (matriz->raiz != nullptr) {
        NodoMatriz* auxFila = matriz->raiz->abajo;
        while (auxFila != nullptr) {
            NodoMatriz* auxCol = auxFila->derecha;
            while (auxCol != nullptr) {
                QJsonObject asiento;
                asiento["fila"] = auxCol->fila;
                asiento["columna"] = auxCol->columna;
                // NOTA: En la Fase 2, el "cliente" de la matriz guarda el codigo_reserva
                asiento["codigo_reserva"] = QString::fromStdString(auxCol->cliente);

                asientosOcupados.append(asiento);
                auxCol = auxCol->derecha;
            }
            auxFila = auxFila->abajo;
        }
    }

    root["asientos_ocupados"] = asientosOcupados;
    QJsonDocument doc(root);

    QFile archivo(ruta);
    if (archivo.open(QIODevice::WriteOnly)) {
        archivo.write(doc.toJson());
        archivo.close();
    }
}

// ==========================================================
// 4. CARGAR LA MATRIZ DE UNA FUNCIÓN ESPECÍFICA
// ==========================================================
void GestorJSON::cargarMatrizFuncion(Funcion f, MatrizDispersa* matriz) {
    // 1. Vaciamos la matriz actual e inicializamos la estructura con sus dimensiones
    matriz->eliminarFuncion();
    matriz->crearFuncion(f.filas, f.columnas);

    // 2. Buscamos el archivo JSON de esta función
    QString ruta = QCoreApplication::applicationDirPath() + "/" + QString::fromStdString(f.archivo_asientos);
    QFile archivo(ruta);

    // Si no existe, es una función nueva sin reservas, devolvemos la matriz vacía
    if (!archivo.open(QIODevice::ReadOnly)) return;

    QByteArray datos = archivo.readAll();
    archivo.close();

    QJsonDocument doc = QJsonDocument::fromJson(datos);
    if (doc.isNull() || !doc.isObject()) return;

    QJsonObject root = doc.object();
    if (root.contains("asientos_ocupados") && root["asientos_ocupados"].isArray()) {
        QJsonArray asientos = root["asientos_ocupados"].toArray();

        for (int i = 0; i < asientos.size(); i++) {
            QJsonObject asiento = asientos[i].toObject();
            int fila = asiento["fila"].toInt();
            int col = asiento["columna"].toInt();
            string cod_reserva = asiento["codigo_reserva"].toString().toStdString();

            // Insertamos en la matriz. Usaremos el campo "cliente" de NodoMatriz para guardar el código de la reserva.
            matriz->reservar(fila, col, cod_reserva);
        }
    }
}