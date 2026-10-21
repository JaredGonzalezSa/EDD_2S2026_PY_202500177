#include "blockchain.h"
#include <QCoreApplication>
#include <QDir>
#include <QRegularExpression>
#include <QMap>
#include <iostream>

Blockchain::Blockchain(QString rutaBase) {
    cabeza = nullptr;
    totalBloques = 0;

    capacidadPendientes = 8;
    cantidadPendientes = 0;
    transaccionesPendientes = new Transaccion[capacidadPendientes];

    if (!rutaBase.isEmpty()) {
        rutaCarpetaBlocks = rutaBase;
    } else {
        QString appDir = QCoreApplication::applicationDirPath();
        // Definir carpeta estándar 'blocks' junto al ejecutable
        rutaCarpetaBlocks = QDir(appDir).absoluteFilePath("blocks");

        // Si ya existían bloques en CWD o ruta relativa, adoptar esa carpeta
        if (!QDir(rutaCarpetaBlocks).exists()) {
            if (QDir("blocks").exists()) {
                rutaCarpetaBlocks = QDir("blocks").absolutePath();
            } else if (QDir(appDir + "/../../blocks").exists()) {
                rutaCarpetaBlocks = QDir(appDir + "/../../blocks").absolutePath();
            }
        }
    }
    // Asegurar siempre la creación física del directorio en disco
    QDir().mkpath(rutaCarpetaBlocks);
}

Blockchain::~Blockchain() {
    Bloque* actual = cabeza;
    while (actual) {
        Bloque* sig = actual->siguiente;
        delete actual;
        actual = sig;
    }
    cabeza = nullptr;

    if (transaccionesPendientes) {
        delete[] transaccionesPendientes;
        transaccionesPendientes = nullptr;
    }
}

QString Blockchain::getRutaBlocks() const {
    return rutaCarpetaBlocks;
}

void Blockchain::setRutaBlocks(const QString& ruta) {
    rutaCarpetaBlocks = ruta;
    QDir dir(rutaCarpetaBlocks);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
}

void Blockchain::redimensionarPendientes(int nuevaCapacidad) {
    if (nuevaCapacidad <= capacidadPendientes) return;
    Transaccion* nuevoArr = new Transaccion[nuevaCapacidad];
    for (int i = 0; i < cantidadPendientes; i++) {
        nuevoArr[i] = transaccionesPendientes[i];
    }
    delete[] transaccionesPendientes;
    transaccionesPendientes = nuevoArr;
    capacidadPendientes = nuevaCapacidad;
}

void Blockchain::encolarTransaccion(const Transaccion& t) {
    if (cantidadPendientes >= capacidadPendientes) {
        redimensionarPendientes(capacidadPendientes * 2);
    }
    transaccionesPendientes[cantidadPendientes++] = t;
}

int Blockchain::getCantidadPendientes() const {
    return cantidadPendientes;
}

Transaccion* Blockchain::getTransaccionesPendientes() const {
    return transaccionesPendientes;
}

void Blockchain::limpiarPendientes() {
    cantidadPendientes = 0;
}

void Blockchain::insertarPorDelante(Bloque* nuevoBloque) {
    if (!nuevoBloque) return;
    nuevoBloque->siguiente = cabeza;
    cabeza = nuevoBloque;
    totalBloques++;
}

Bloque* Blockchain::getUltimoBloque() const {
    return cabeza;
}

Bloque* Blockchain::getUltimoBloqueValido() const {
    // La lista está ordenada por delante (cabeza = más reciente).
    // Recorremos hasta encontrar el primer bloque con esValido == true.
    Bloque* actual = cabeza;
    while (actual) {
        if (actual->esValido) {
            return actual;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

Bloque* Blockchain::buscarBloquePorIndex(int index) const {
    Bloque* actual = cabeza;
    while (actual) {
        if (actual->index == index) {
            return actual;
        }
        actual = actual->siguiente;
    }
    return nullptr;
}

Bloque* Blockchain::generarNuevoBloque() {
    int nuevoIndex = totalBloques;
    string prevHash = (cabeza ? cabeza->hash : "0000");

    Bloque* nuevo = new Bloque(nuevoIndex, prevHash);
    
    // Transferir transacciones pendientes
    for (int i = 0; i < cantidadPendientes; i++) {
        nuevo->agregarTransaccion(transaccionesPendientes[i]);
    }

    // Minar bloque con PoW (0000)
    nuevo->minarBloque();

    // Guardar en disco asegurando que el directorio exista
    QDir().mkpath(rutaCarpetaBlocks);
    QString rutaArchivo = QDir(rutaCarpetaBlocks).absoluteFilePath(QString("block%1.json").arg(nuevoIndex));
    nuevo->guardarEnArchivo(rutaArchivo);

    // Respaldo de seguridad en carpeta blocks del directorio de trabajo si es distinta
    QString rutaCwdBlocks = QDir("blocks").absoluteFilePath(QString("block%1.json").arg(nuevoIndex));
    if (QDir::cleanPath(rutaCwdBlocks) != QDir::cleanPath(rutaArchivo)) {
        QDir().mkpath(QDir("blocks").absolutePath());
        nuevo->guardarEnArchivo(rutaCwdBlocks);
    }

    // Insertar por delante
    insertarPorDelante(nuevo);

    // Limpiar cola temporal de transacciones
    limpiarPendientes();

    return nuevo;
}

void Blockchain::cargarYAuditarDesdeDisco() {
    // 1. Limpiar la cadena en memoria previa
    Bloque* act = cabeza;
    while (act) {
        Bloque* sig = act->siguiente;
        delete act;
        act = sig;
    }
    cabeza = nullptr;
    totalBloques = 0;

    // Buscar en rutaCarpetaBlocks y en ubicaciones alternativas si estuviera vacía
    QStringList rutasCandidatas;
    rutasCandidatas << rutaCarpetaBlocks;
    QString appDir = QCoreApplication::applicationDirPath();
    rutasCandidatas << QDir(appDir).absoluteFilePath("blocks");
    rutasCandidatas << QDir("blocks").absolutePath();
    rutasCandidatas << QDir(appDir + "/../blocks").absolutePath();
    rutasCandidatas << QDir(appDir + "/../../blocks").absolutePath();

    QStringList filtros;
    filtros << "block*.json";
    QFileInfoList archivos;

    for (const QString& candidata : rutasCandidatas) {
        QDir d(candidata);
        if (d.exists()) {
            QFileInfoList lista = d.entryInfoList(filtros, QDir::Files, QDir::Name);
            if (!lista.isEmpty()) {
                archivos = lista;
                rutaCarpetaBlocks = candidata;
                break;
            }
        }
    }

    if (archivos.isEmpty()) {
        QDir().mkpath(rutaCarpetaBlocks);
        return;
    }

    // 3. Cargar bloques organizados por índice numérico
    // Encontramos el índice máximo para alojar en un arreglo ordenado
    int maxIndex = -1;
    QRegularExpression rx("block(\\d+)\\.json", QRegularExpression::CaseInsensitiveOption);

    for (const QFileInfo& fi : archivos) {
        auto match = rx.match(fi.fileName());
        if (match.hasMatch()) {
            int idx = match.captured(1).toInt();
            if (idx > maxIndex) maxIndex = idx;
        }
    }

    if (maxIndex < 0) return;

    Bloque** arregloBloques = new Bloque*[maxIndex + 1];
    for (int i = 0; i <= maxIndex; i++) {
        arregloBloques[i] = nullptr;
    }

    for (const QFileInfo& fi : archivos) {
        auto match = rx.match(fi.fileName());
        if (match.hasMatch()) {
            int idx = match.captured(1).toInt();
            if (idx <= maxIndex) {
                Bloque* b = Bloque::cargarDesdeArchivo(fi.absoluteFilePath());
                if (b) {
                    arregloBloques[idx] = b;
                }
            }
        }
    }

    // 4. Auditar la cadena de bloques desde el 0 hacia adelante
    bool cadenaRota = false;
    for (int i = 0; i <= maxIndex; i++) {
        Bloque* b = arregloBloques[i];
        if (!b) {
            cadenaRota = true;
            continue;
        }

        if (cadenaRota) {
            // Si la cadena ya fue vulnerada antes, este y todos los siguientes son rojos (inválidos)
            b->esValido = false;
            continue;
        }

        // Validación del Bloque 0 (Génesis)
        if (i == 0) {
            bool hashPrevValido = (b->previousHash == "0000");
            bool hashIntValido = b->verificarIntegridadInterna();
            if (hashPrevValido && hashIntValido && b->index == 0) {
                b->esValido = true;
            } else {
                b->esValido = false;
                cadenaRota = true;
            }
        } else {
            // Bloque i > 0
            Bloque* bPrev = arregloBloques[i - 1];
            bool prevCoincide = (bPrev != nullptr && b->previousHash == bPrev->hash);
            bool hashIntValido = b->verificarIntegridadInterna();
            bool indexCoincide = (b->index == i);

            if (prevCoincide && hashIntValido && indexCoincide) {
                b->esValido = true;
            } else {
                b->esValido = false;
                cadenaRota = true;
            }
        }
    }

    // 5. Insertar en la lista enlazada por delante:
    // Para que cabeza sea el último (maxIndex) y b->siguiente sea el anterior,
    // insertamos desde 0 hasta maxIndex usando insertarPorDelante.
    for (int i = 0; i <= maxIndex; i++) {
        if (arregloBloques[i]) {
            insertarPorDelante(arregloBloques[i]);
        }
    }

    delete[] arregloBloques;
}

void Blockchain::reconstruirTablaHash(TablaHash* tablaHash) {
    if (!tablaHash) return;

    // Buscamos el último bloque válido
    Bloque* ultValido = getUltimoBloqueValido();
    if (!ultValido) return;

    int maxIndexValido = ultValido->index;

    // Recorremos los bloques desde el génesis (0) hasta maxIndexValido
    for (int i = 0; i <= maxIndexValido; i++) {
        Bloque* b = buscarBloquePorIndex(i);
        if (b && b->esValido) {
            for (int j = 0; j < b->cantidadTransacciones; j++) {
                const Transaccion& t = b->transacciones[j];
                Reserva r(t.codigo_reserva, t.codigo_funcion, t.fila, t.columna, t.fecha_pago);
                tablaHash->insertar(r);
            }
        }
    }
}

QString Blockchain::generarDotBlockchain() const {
    QString dot = "digraph Blockchain {\n";
    dot += "    rankdir=LR;\n";
    dot += "    bgcolor=\"white\";\n";
    dot += "    node [shape=none, fontname=\"Segoe UI\"];\n";
    dot += "    edge [fontname=\"Segoe UI\", fontsize=10, color=\"#333333\", penwidth=2.0];\n";

    if (!cabeza) {
        dot += "    vacio [shape=box, label=\"Blockchain Vacía\"];\n";
        dot += "}\n";
        return dot;
    }

    // Generar nodos desde la cabeza (más reciente) hacia el génesis
    Bloque* actual = cabeza;
    while (actual) {
        QString colorFondo = actual->esValido ? "#D4EDDA" : "#F8D7DA";
        QString colorBorde = actual->esValido ? "#28A745" : "#DC3545";
        QString colorHeader = actual->esValido ? "#C3E6CB" : "#F5C6CB";
        QString estado = actual->esValido ? "VÁLIDO / ÍNTEGRO" : "COMPROMETIDO / MANIPULADO";

        QString prevCorto = QString::fromStdString(actual->previousHash);
        if (prevCorto.length() > 20) prevCorto = prevCorto.left(20) + "...";

        QString hashCorto = QString::fromStdString(actual->hash);
        if (hashCorto.length() > 20) hashCorto = hashCorto.left(20) + "...";

        QString rootCorto = QString::fromStdString(actual->rootMerkle);
        if (rootCorto.length() > 20) rootCorto = rootCorto.left(20) + "...";

        dot += QString("    b%1 [label=<\n"
                       "      <table border=\"2\" cellborder=\"0\" cellspacing=\"4\" cellpadding=\"8\" bgcolor=\"%2\" color=\"%3\" style=\"rounded\">\n"
                       "        <tr><td colspan=\"2\" bgcolor=\"%4\" align=\"center\"><font point-size=\"13\"><b>Block: #%5 (%6)</b></font></td></tr>\n"
                       "        <hr/>\n"
                       "        <tr><td align=\"left\"><b>Timestamp:</b></td><td align=\"left\">%7</td></tr>\n"
                       "        <tr><td align=\"left\"><b>Nonce:</b></td><td align=\"left\">%8</td></tr>\n"
                       "        <tr><td align=\"left\"><b>Data:</b></td><td align=\"left\">%9 transacciones registradas</td></tr>\n"
                       "        <tr><td align=\"left\"><b>RootMerkle:</b></td><td align=\"left\">%10</td></tr>\n"
                       "        <tr><td align=\"left\"><b>Prev:</b></td><td align=\"left\">%11</td></tr>\n"
                       "        <tr><td align=\"left\"><b>Hash:</b></td><td align=\"left\">%12</td></tr>\n"
                       "      </table>\n"
                       "    >];\n")
                   .arg(actual->index)
                   .arg(colorFondo)
                   .arg(colorBorde)
                   .arg(colorHeader)
                   .arg(actual->index)
                   .arg(estado)
                   .arg(QString::fromStdString(actual->timestamp))
                   .arg(actual->nonce)
                   .arg(actual->cantidadTransacciones)
                   .arg(rootCorto)
                   .arg(prevCorto)
                   .arg(hashCorto);

        actual = actual->siguiente;
    }

    // Enlaces de flecha: cada bloque apunta a su bloque anterior (insertados por delante)
    actual = cabeza;
    while (actual && actual->siguiente) {
        dot += QString("    b%1 -> b%2 [label=\" enlace\"];\n")
                   .arg(actual->index)
                   .arg(actual->siguiente->index);
        actual = actual->siguiente;
    }

    dot += "}\n";
    return dot;
}

QString Blockchain::generarDotMerkleBloque(int indexBloque) const {
    Bloque* b = buscarBloquePorIndex(indexBloque);
    if (!b) {
        return "digraph ArbolMerkle { vacio [label=\"Bloque no encontrado\"]; }";
    }

    ArbolMerkle am;
    am.construir(b->transacciones, b->cantidadTransacciones);
    return am.generarDot();
}

bool Blockchain::obtenerResumenVentas(int& totalBoletos, double& montoTotal, QString& desglose) const {
    Bloque* ultValido = getUltimoBloqueValido();
    if (!ultValido) {
        totalBoletos = 0;
        montoTotal = 0.0;
        desglose = "No hay bloques válidos registrados en la Blockchain.\n";
        if (cantidadPendientes > 0) {
            desglose += QString("\n(Nota: Hay %1 transacciones en cola temporal esperando minado en el próximo bloque).").arg(cantidadPendientes);
        }
        return false;
    }

    // 1. Recorrer todos los bloques válidos de la cadena desde el génesis (0) hasta el último válido
    totalBoletos = 0;
    montoTotal = 0.0;

    QMap<QString, int> boletosPorFuncion;
    QMap<QString, double> montoPorFuncion;
    QMap<QString, int> boletosPorFecha;
    QMap<QString, double> montoPorFecha;

    QString desgloseBloques = "";
    int maxIndexValido = ultValido->index;

    for (int bIdx = 0; bIdx <= maxIndexValido; bIdx++) {
        Bloque* b = buscarBloquePorIndex(bIdx);
        if (!b || !b->esValido) continue;

        totalBoletos += b->cantidadTransacciones;
        double subtotalBloque = 0.0;

        desgloseBloques += QString("► BLOQUE #%1 (Timestamp: %2 | Hash: %3...)\n")
                               .arg(b->index)
                               .arg(QString::fromStdString(b->timestamp))
                               .arg(QString::fromStdString(b->hash).left(16));

        if (b->cantidadTransacciones == 0) {
            desgloseBloques += "   (Bloque de control sin compras registradas)\n";
        } else {
            for (int tIdx = 0; tIdx < b->cantidadTransacciones; tIdx++) {
                const Transaccion& t = b->transacciones[tIdx];
                montoTotal += t.monto;
                subtotalBloque += t.monto;

                QString codF = QString::fromStdString(t.codigo_funcion);
                boletosPorFuncion[codF] += 1;
                montoPorFuncion[codF] += t.monto;

                QString fecha = QString::fromStdString(t.fecha_pago);
                boletosPorFecha[fecha] += 1;
                montoPorFecha[fecha] += t.monto;

                desgloseBloques += QString("   [%1] Tx: %2 | Reserva: %3 | Cli: %4 | Fun: %5 | Asiento: [%6][%7] | %8 | Q%9 | %10\n")
                                       .arg(tIdx + 1)
                                       .arg(QString::fromStdString(t.codigo_transaccion))
                                       .arg(QString::fromStdString(t.codigo_reserva))
                                       .arg(QString::fromStdString(t.id_cliente))
                                       .arg(codF)
                                       .arg(t.fila)
                                       .arg(t.columna)
                                       .arg(QString::fromStdString(t.metodo_pago))
                                       .arg(t.monto, 0, 'f', 2)
                                       .arg(fecha);
            }
        }
        desgloseBloques += QString("   Subtotal Bloque #%1: Q%2 (%3 boletos)\n\n")
                               .arg(b->index).arg(subtotalBloque, 0, 'f', 2).arg(b->cantidadTransacciones);
    }

    // 2. Construir balance general estructurado
    desglose = "========================================================\n";
    desglose += "        BALANCE FINANCIERO DE VENTAS (BLOCKCHAIN)        \n";
    desglose += "========================================================\n\n";
    desglose += QString("• TOTAL BOLETOS VENDIDOS:  %1\n").arg(totalBoletos);
    desglose += QString("• MONTO TOTAL RECAUDADO:   Q%1\n").arg(montoTotal, 0, 'f', 2);
    desglose += QString("• ÚLTIMO BLOQUE VÁLIDO:    Bloque #%1 (Hash: %2...)\n\n")
                    .arg(ultValido->index)
                    .arg(QString::fromStdString(ultValido->hash).left(16));

    // Desglose por función
    desglose += "--- DESGLOSE POR FUNCIÓN ---\n";
    for (auto it = boletosPorFuncion.begin(); it != boletosPorFuncion.end(); ++it) {
        desglose += QString("• Función %1: %2 boletos vendidos  ->  Recaudado: Q%3\n")
                        .arg(it.key()).arg(it.value()).arg(montoPorFuncion[it.key()], 0, 'f', 2);
    }
    if (boletosPorFuncion.isEmpty()) desglose += "Sin ventas por función registradas.\n";
    desglose += "\n";

    // Desglose por fecha
    desglose += "--- DESGLOSE POR FECHA DE PAGO ---\n";
    for (auto it = boletosPorFecha.begin(); it != boletosPorFecha.end(); ++it) {
        desglose += QString("• Fecha %1: %2 boletos vendidos  ->  Recaudado: Q%3\n")
                        .arg(it.key()).arg(it.value()).arg(montoPorFecha[it.key()], 0, 'f', 2);
    }
    if (boletosPorFecha.isEmpty()) desglose += "Sin ventas por fecha registradas.\n";
    desglose += "\n";

    // Desglose por bloques
    desglose += "--- DESGLOSE DETALLADO POR BLOQUE ---\n";
    desglose += desgloseBloques;

    if (cantidadPendientes > 0) {
        desglose += QString("--------------------------------------------------------\n"
                            "(Nota: Hay %1 transacciones en cola temporal esperando el próximo bloque).\n")
                        .arg(cantidadPendientes);
    }

    return true;
}

bool Blockchain::buscarTransaccion(const string& codTrans, Transaccion& transEncontrada, int& indexBloque, string& hashBloque) const {
    QString qTarget = QString::fromStdString(codTrans).trimmed().toUpper();

    // 1. Buscar en todos los bloques de la cadena (tanto válidos como auditados)
    Bloque* actual = cabeza;
    while (actual) {
        for (int i = 0; i < actual->cantidadTransacciones; i++) {
            QString qTx = QString::fromStdString(actual->transacciones[i].codigo_transaccion).trimmed().toUpper();
            QString qRes = QString::fromStdString(actual->transacciones[i].codigo_reserva).trimmed().toUpper();
            if (qTx == qTarget || qRes == qTarget) {
                transEncontrada = actual->transacciones[i];
                indexBloque = actual->index;
                hashBloque = actual->hash;
                return true;
            }
        }
        actual = actual->siguiente;
    }

    // 2. Si aún no está en un bloque minado, revisar si está en las transacciones pendientes en memoria
    for (int i = 0; i < cantidadPendientes; i++) {
        QString qPendingTx = QString::fromStdString(transaccionesPendientes[i].codigo_transaccion).trimmed().toUpper();
        QString qPendingRes = QString::fromStdString(transaccionesPendientes[i].codigo_reserva).trimmed().toUpper();
        if (qPendingTx == qTarget || qPendingRes == qTarget) {
            transEncontrada = transaccionesPendientes[i];
            indexBloque = -1; // Indica encolada pendiente de minar
            hashBloque = "(En cola temporal de transacciones, esperando minado)";
            return true;
        }
    }

    return false;
}

