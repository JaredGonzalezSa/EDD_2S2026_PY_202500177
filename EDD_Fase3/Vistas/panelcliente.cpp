#include "panelcliente.h"
#include "ui_panelcliente.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QStringList>
#include <QDate>
#include <QDateTime>
#include <QDialog>
#include <QVBoxLayout>
#include <QTextEdit>

PanelCliente::PanelCliente(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelCliente)
{
    ui->setupUi(this);

    arbolCartelera = nullptr;
    arbolFunciones = nullptr;
    arbolClientes = nullptr;
    tablaReservas = nullptr;
    salaCine = nullptr;
    listaPromos = nullptr;
    listaSolicitudes = nullptr;
    grafoSedes = nullptr;
    blockchain = nullptr;

    ui->tablaCarteleraCliente->setColumnCount(8);
    QStringList headers = {"CÓDIGO", "TÍTULO", "GÉNERO", "DURACIÓN", "CLASIF", "IDIOMA", "ESTRENO", "FIN"};
    ui->tablaCarteleraCliente->setHorizontalHeaderLabels(headers);
    ui->tablaCarteleraCliente->horizontalHeader()->setSectionResizeMode(QHeaderView::Interactive);
    ui->tablaCarteleraCliente->setEditTriggers(QAbstractItemView::NoEditTriggers);

    ui->tablaSalaCliente->setEditTriggers(QAbstractItemView::NoEditTriggers);
    ui->tablaSalaCliente->horizontalHeader()->setDefaultSectionSize(60);
    ui->tablaSalaCliente->verticalHeader()->setDefaultSectionSize(60);
}

PanelCliente::~PanelCliente() {
    delete ui;
}

void PanelCliente::setEstructuras(ArbolBST* bst, ArbolAVL* avl, ArbolB* b, TablaHash* hash, MatrizDispersa* sala, ListaPromociones* promos, ListaSolicitudes* sol, GrafoSedes* grafo, Blockchain* bc) {
    this->arbolCartelera = bst;
    this->arbolFunciones = avl;
    this->arbolClientes = b;
    this->tablaReservas = hash;
    this->salaCine = sala;
    this->listaPromos = promos;
    this->listaSolicitudes = sol;
    this->grafoSedes = grafo;
    this->blockchain = bc;
}

void PanelCliente::setClienteLogueado(QString id) {
    this->idClienteLogueado = id;
}

void PanelCliente::refrescarInterfaz() {
    if (!arbolCartelera || !salaCine) return;

    ui->tablaCarteleraCliente->setRowCount(0);
    int fila = 0;
    inordenTablaCliente(arbolCartelera->raiz, fila);

    salaCine->eliminarFuncion();
    dibujarMatrizCliente();
    funcionActiva.codigo_funcion = "";

    // Restauramos la carga de Promociones
    ui->listaPromosCliente->clear();
    ui->listaBeneficiosCliente->clear();
    if(listaPromos != nullptr && listaPromos->primero != nullptr) {
        NodoPromocion* aux = listaPromos->primero;
        do {
            QString itemVisual = QString::fromStdString(aux->promocion.codigo + " - " + aux->promocion.nombre + " (Válido: " + aux->promocion.vigencia + ")");
            ui->listaPromosCliente->addItem(itemVisual);
            aux = aux->siguiente;
        } while (aux != listaPromos->primero);
    }
}

void PanelCliente::inordenTablaCliente(NodoBST* nodo, int& fila) {
    if (nodo != nullptr) {
        inordenTablaCliente(nodo->izquierdo, fila);
        ui->tablaCarteleraCliente->insertRow(fila);
        ui->tablaCarteleraCliente->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.codigo)));
        ui->tablaCarteleraCliente->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.titulo)));
        ui->tablaCarteleraCliente->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.genero)));
        ui->tablaCarteleraCliente->setItem(fila, 3, new QTableWidgetItem(QString::number(nodo->pelicula.duracion) + " min"));
        ui->tablaCarteleraCliente->setItem(fila, 4, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.clasificacion)));
        ui->tablaCarteleraCliente->setItem(fila, 5, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.idioma)));
        ui->tablaCarteleraCliente->setItem(fila, 6, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_estreno)));
        ui->tablaCarteleraCliente->setItem(fila, 7, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_fin)));
        fila++;
        inordenTablaCliente(nodo->derecho, fila);
    }
}

void PanelCliente::dibujarMatrizCliente() {
    ui->tablaSalaCliente->clear();
    if(salaCine->totalFilas == 0 || salaCine->totalColumnas == 0) return;

    ui->tablaSalaCliente->setRowCount(salaCine->totalFilas);
    ui->tablaSalaCliente->setColumnCount(salaCine->totalColumnas);

    QStringList headersCol, headersRow;
    for(int i = 1; i <= salaCine->totalColumnas; i++) headersCol << QString::number(i);
    for(int i = 1; i <= salaCine->totalFilas; i++) headersRow << QString::number(i);
    ui->tablaSalaCliente->setHorizontalHeaderLabels(headersCol);
    ui->tablaSalaCliente->setVerticalHeaderLabels(headersRow);

    for(int f = 0; f < salaCine->totalFilas; f++) {
        for(int c = 0; c < salaCine->totalColumnas; c++) {
            QTableWidgetItem *asientoVacio = new QTableWidgetItem("Libre");
            asientoVacio->setBackground(QColor("#4CAF50"));
            asientoVacio->setForeground(QColor("white"));
            asientoVacio->setTextAlignment(Qt::AlignCenter);
            ui->tablaSalaCliente->setItem(f, c, asientoVacio);
        }
    }

    if(salaCine->raiz != nullptr) {
        NodoMatriz* auxFila = salaCine->raiz->abajo;
        while(auxFila != nullptr) {
            NodoMatriz* auxCol = auxFila->derecha;
            while(auxCol != nullptr) {
                QTableWidgetItem *asientoOcupado = new QTableWidgetItem(QString::fromStdString(auxCol->cliente));
                asientoOcupado->setBackground(QColor("#E50914"));
                asientoOcupado->setForeground(QColor("white"));
                asientoOcupado->setTextAlignment(Qt::AlignCenter);
                ui->tablaSalaCliente->setItem(auxFila->fila - 1, auxCol->columna - 1, asientoOcupado);
                auxCol = auxCol->derecha;
            }
            auxFila = auxFila->abajo;
        }
    }
}

void PanelCliente::on_btnBuscarPelicula_clicked() {
    QString codBuscado = ui->txtBuscarPelicula->text();
    if(codBuscado.trimmed().isEmpty()) return;
    
    // Ahora busca por nombre (parcial o completo) en lugar de código
    NodoBST* resultado = arbolCartelera->buscarPorNombre(codBuscado.toStdString());
    if (resultado != nullptr) {
        QString info = "Película Encontrada:\n\n";
        info += "Código: " + QString::fromStdString(resultado->pelicula.codigo) + "\n";
        info += "Título: " + QString::fromStdString(resultado->pelicula.titulo) + "\n";
        info += "Género: " + QString::fromStdString(resultado->pelicula.genero) + "\n";
        info += "Duración: " + QString::number(resultado->pelicula.duracion) + " min\n";
        info += "Clasificación: " + QString::fromStdString(resultado->pelicula.clasificacion) + "\n";
        info += "Idioma: " + QString::fromStdString(resultado->pelicula.idioma) + "\n";
        info += "Estreno: " + QString::fromStdString(resultado->pelicula.fecha_estreno) + "\n";
        info += "Fin: " + QString::fromStdString(resultado->pelicula.fecha_fin) + "\n\n";
        
        // Agregar Funciones Disponibles
        QStringList funcionesDisp;
        arbolFunciones->obtenerFuncionesPorPelicula(resultado->pelicula.codigo, funcionesDisp);
        info += "--- FUNCIONES ACTIVAS ---\n";
        if (funcionesDisp.isEmpty()) {
            info += "No hay funciones programadas para esta película.";
        } else {
            for (const QString& funcStr : funcionesDisp) {
                info += "• " + funcStr + "\n";
            }
        }
        
        QMessageBox::information(this, "Búsqueda Exitosa", info);
    } else {
        QMessageBox::warning(this, "No Encontrado", "No se encontró ninguna película que coincida con '" + codBuscado + "'.");
    }
}

// NUEVO: Slot dinámico para filtrar la tabla conforme escribe el usuario
void PanelCliente::on_txtBuscarPelicula_textChanged(const QString &arg1) {
    QString busqueda = arg1.trimmed().toLower();
    
    for (int i = 0; i < ui->tablaCarteleraCliente->rowCount(); ++i) {
        QTableWidgetItem *itemTitulo = ui->tablaCarteleraCliente->item(i, 1); // Columna 1 es el Título
        if (itemTitulo) {
            QString titulo = itemTitulo->text().toLower();
            if (titulo.contains(busqueda)) {
                ui->tablaCarteleraCliente->setRowHidden(i, false);
            } else {
                ui->tablaCarteleraCliente->setRowHidden(i, true);
            }
        }
    }
}

void PanelCliente::on_tablaCarteleraCliente_cellClicked(int row, int column) {
    Q_UNUSED(column);
    QString codPelicula = ui->tablaCarteleraCliente->item(row, 0)->text();
    QString tituloPelicula = ui->tablaCarteleraCliente->item(row, 1)->text();
    
    // 1. Ver sedes donde está disponible la película (Grafo Fase 3)
    QStringList sedesPeli;
    arbolFunciones->obtenerSedesPorPelicula(codPelicula.toStdString(), sedesPeli);
    
    if (sedesPeli.isEmpty()) {
        // Fallback si alguna función no tiene sede
        QStringList funcionesDisp;
        arbolFunciones->obtenerFuncionesPorPelicula(codPelicula.toStdString(), funcionesDisp);
        
        if (funcionesDisp.isEmpty()) {
            QMessageBox::information(this, "Funciones", "No hay funciones disponibles para esta película.");
            return;
        }
        
        bool ok;
        QString seleccion = QInputDialog::getItem(this, "Seleccionar Función", 
                                                  "Funciones para: " + tituloPelicula, 
                                                  funcionesDisp, 0, false, &ok);
        if (ok && !seleccion.isEmpty()) {
            QString codFuncion = seleccion.split(" - ").first();
            NodoAVL* nodoF = arbolFunciones->buscar(codFuncion.toStdString());
            if (nodoF != nullptr) {
                funcionActiva = nodoF->funcion;
                GestorJSON::cargarMatrizFuncion(funcionActiva, salaCine);
                dibujarMatrizCliente();
                QMessageBox::information(this, "Matriz Cargada", "Se ha cargado la sala para la función seleccionada.\nAhora puede hacer clic en 'Reservar Asiento' para elegir su lugar.");
            }
        }
        return;
    }

    // 2. El cliente selecciona en qué sede desea ver la película
    QStringList opcionesSedes;
    for (const QString& codS : sedesPeli) {
        NodoSede* ns = (grafoSedes != nullptr) ? grafoSedes->buscarSede(codS.toStdString()) : nullptr;
        QString nomSede = ns ? QString::fromStdString(ns->sede.nombre) : "";
        QString dirSede = ns ? QString::fromStdString(ns->sede.direccion) : "";
        opcionesSedes.append(codS + " - " + nomSede + " (" + dirSede + ")");
    }

    bool okSede;
    QString sedeElegida = QInputDialog::getItem(this, "Sedes Disponibles", 
                                                "Sedes donde se proyecta '" + tituloPelicula + "':", 
                                                opcionesSedes, 0, false, &okSede);
    if (!okSede || sedeElegida.isEmpty()) return;

    QString codSede = sedeElegida.split(" - ").first();

    // 3. Filtrar funciones de esa película en la sede seleccionada
    QList<Funcion> funcsEnSede;
    arbolFunciones->obtenerFuncionesPorPeliculaYSede(codPelicula.toStdString(), codSede.toStdString(), funcsEnSede);

    if (funcsEnSede.isEmpty()) {
        QMessageBox::information(this, "Funciones", "No se encontraron funciones para esta película en la sede seleccionada.");
        return;
    }

    QStringList opcionesFunciones;
    for (const auto& f : funcsEnSede) {
        opcionesFunciones.append(QString::fromStdString(f.codigo_funcion) + " | Sala: " + 
                                QString::fromStdString(f.sala) + " | Horario: " + 
                                QString::fromStdString(f.horario) + " | Fecha: " + 
                                QString::fromStdString(f.fecha));
    }

    bool okFunc;
    QString funcElegida = QInputDialog::getItem(this, "Seleccionar Función", 
                                                "Funciones en " + codSede + " para " + tituloPelicula + ":", 
                                                opcionesFunciones, 0, false, &okFunc);
    if (!okFunc || funcElegida.isEmpty()) return;

    QString codFuncion = funcElegida.split(" | ").first().trimmed();
    NodoAVL* nodoF = arbolFunciones->buscar(codFuncion.toStdString());
    if (nodoF != nullptr) {
        funcionActiva = nodoF->funcion;
        GestorJSON::cargarMatrizFuncion(funcionActiva, salaCine);
        dibujarMatrizCliente();
        QMessageBox::information(this, "Matriz Cargada", "Se ha cargado la sala para " + tituloPelicula + 
                                                         " en sede " + codSede + ".\nAhora puede seleccionar su butaca en el mapa.");
    }
}

void PanelCliente::on_btnSedesSimilares_clicked() {
    if (grafoSedes == nullptr || grafoSedes->getCantidadSedes() == 0) {
        QMessageBox::information(this, "Sedes Similares", "No hay sedes registradas en el sistema.");
        return;
    }

    QString codSedeActual = "";
    if (!funcionActiva.sede.empty()) {
        codSedeActual = QString::fromStdString(funcionActiva.sede);
    } else {
        // Pedir al usuario que elija qué sede consultar
        QList<Sede> todas;
        grafoSedes->obtenerTodasLasSedes(todas);
        QStringList opciones;
        for (const auto& s : todas) {
            opciones.append(QString::fromStdString(s.codigo) + " - " + QString::fromStdString(s.nombre));
        }
        bool ok;
        QString sel = QInputDialog::getItem(this, "Sedes Similares", "Seleccione su sede de preferencia para ver recomendaciones de afinidad:", opciones, 0, false, &ok);
        if (!ok || sel.isEmpty()) return;
        codSedeActual = sel.split(" - ").first();
    }

    QStringList similares = grafoSedes->obtenerSedesSimilares(codSedeActual.toStdString());
    if (similares.isEmpty()) {
        QMessageBox::information(this, "Sedes Similares", "La sede " + codSedeActual + " no comparte catálogo de películas con ninguna otra sede actualmente.");
        return;
    }

    NodoSede* ns = grafoSedes->buscarSede(codSedeActual.toStdString());
    QString nomSede = ns ? QString::fromStdString(ns->sede.nombre) : codSedeActual;

    QString info = "Sedes con mayor afinidad de cartelera respecto a " + codSedeActual + " (" + nomSede + "):\n\n";
    for (int i = 0; i < similares.size(); i++) {
        info += QString::number(i + 1) + ". " + similares[i] + "\n";
    }

    QMessageBox::information(this, "Recomendaciones por Afinidad", info);
}

void PanelCliente::on_btnReservarAsiento_clicked() {
    if (funcionActiva.codigo_funcion.empty()) {
        QMessageBox::warning(this, "Error", "Debe seleccionar una función primero haciendo clic en una película de la cartelera.");
        return;
    }

    QMessageBox::StandardButton resp = QMessageBox::question(this, "Mapa Cargado", "¿Desea reservar un asiento libre (Verde)?", QMessageBox::Yes | QMessageBox::No);
    if (resp == QMessageBox::No) return;

    int fila = QInputDialog::getInt(this, "Reserva", "Fila deseada:", 1, 1, salaCine->totalFilas);
    int col = QInputDialog::getInt(this, "Reserva", "Columna deseada:", 1, 1, salaCine->totalColumnas);

    NodoMatriz* nodoFila = salaCine->buscarFila(fila);
    if (nodoFila != nullptr) {
        NodoMatriz* aux = nodoFila->derecha;
        while(aux != nullptr) {
            if(aux->columna == col) {
                QMessageBox::warning(this, "Asiento Ocupado", "Ese asiento ya está ocupado.");
                return;
            }
            aux = aux->derecha;
        }
    }

    // Solicitud de Método de Pago (Fase 3: Q45.00 tarifa fija)
    QStringList metodos = {"Tarjeta", "Efectivo"};
    bool okMetodo;
    QString metodoPago = QInputDialog::getItem(this, "Pago de Boleto", 
                                               "Tarifa fija: Q45.00\nSeleccione el método de pago:", 
                                               metodos, 0, false, &okMetodo);
    if (!okMetodo || metodoPago.isEmpty()) {
        QMessageBox::information(this, "Operación Cancelada", "Se canceló la compra del boleto.");
        return;
    }

    QString fechaActual = QDate::currentDate().toString("dd-MM-yyyy");
    QString codReserva = "R_" + QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss");
    Reserva nuevaReserva(codReserva.toStdString(), funcionActiva.codigo_funcion, fila, col, fechaActual.toStdString());

    tablaReservas->insertar(nuevaReserva);
    Cliente* cliente = arbolClientes->buscar(idClienteLogueado.toStdString());
    if (cliente != nullptr && cliente->cantidad_reservas < 100) {
        cliente->codigos_reservas[cliente->cantidad_reservas] = codReserva.toStdString();
        cliente->cantidad_reservas++;
    }

    salaCine->reservar(fila, col, codReserva.toStdString());
    GestorJSON::persistirMatrizFuncion(funcionActiva, salaCine);
    
    // PERSISTENCIA FASE 2: Clientes y Reservas
    QString rutaClientes = QCoreApplication::applicationDirPath() + "/clientes.json";
    GestorJSON::persistirClientesYReservas(rutaClientes, arbolClientes, tablaReservas);

    // REGISTRO Y ENCOLAMIENTO EN BLOCKCHAIN (FASE 3)
    QString codTrans = QString("T%1").arg(QDateTime::currentDateTime().toString("mmsszzz"));
    Transaccion nuevaTx(codTrans.toStdString(), codReserva.toStdString(), idClienteLogueado.toStdString(), 
                        funcionActiva.codigo_funcion, fila, col, 45.0, metodoPago.toStdString(), fechaActual.toStdString());

    QString mensajeExito = QString("¡Compra y Reserva Exitosa!\n\n"
                                   "Código Transacción: %1\n"
                                   "Código Reserva: %2\n"
                                   "Función: %3\n"
                                   "Asiento: Fila %4, Columna %5\n"
                                   "Total Pagado: Q45.00\n"
                                   "Método de Pago: %6\n"
                                   "Fecha: %7")
                               .arg(codTrans)
                               .arg(codReserva)
                               .arg(QString::fromStdString(funcionActiva.codigo_funcion))
                               .arg(fila)
                               .arg(col)
                               .arg(metodoPago)
                               .arg(fechaActual);

    if (blockchain != nullptr) {
        blockchain->encolarTransaccion(nuevaTx);
        int pendientes = blockchain->getCantidadPendientes();

        if (pendientes >= 4) {
            Bloque* bMinado = blockchain->generarNuevoBloque();
            if (bMinado) {
                mensajeExito += QString("\n\n★ ¡AUTOMINADO BLOCKCHAIN ACTIVADO! ★\n"
                                        "Se acumularon 4 transacciones de compra.\n"
                                        "Se ha minado automáticamente el Bloque #%1.\n"
                                        "Hash: %2...")
                                    .arg(bMinado->index)
                                    .arg(QString::fromStdString(bMinado->hash).left(16));
            }
        } else {
            mensajeExito += QString("\n\n(Transacciones acumuladas en memoria: %1/4 para autominado)").arg(pendientes);
        }
    }

    QMessageBox::information(this, "Éxito", mensajeExito);
    dibujarMatrizCliente();
}

void PanelCliente::on_btnCancelarReserva_clicked() {
    Cliente* cliente = arbolClientes->buscar(idClienteLogueado.toStdString());
    if (cliente == nullptr || cliente->cantidad_reservas == 0) {
        QMessageBox::information(this, "Cancelar", "No tienes reservas registradas.");
        return;
    }

    QStringList reservasDisp;
    for (int i = 0; i < cliente->cantidad_reservas; i++) {
        string cod_reserva = cliente->codigos_reservas[i];
        Reserva* r = tablaReservas->buscar(cod_reserva);
        if (r != nullptr) {
            reservasDisp.append(QString::fromStdString(r->codigo_reserva) + " (F: " + QString::fromStdString(r->codigo_funcion) + " - Asiento: [" + QString::number(r->fila) + "][" + QString::number(r->columna) + "])");
        }
    }
    
    if (reservasDisp.isEmpty()) {
        QMessageBox::information(this, "Cancelar", "Tus reservas ya no son válidas o no se encontraron.");
        return;
    }

    bool ok;
    QString seleccion = QInputDialog::getItem(this, "Cancelar Reserva", "Seleccione la reserva a cancelar:", reservasDisp, 0, false, &ok);
    if (!ok || seleccion.isEmpty()) return;

    QString codReserva = seleccion.split(" ").first(); // Obtiene el cod_reserva (ej: R_2026...)

    Reserva* res = tablaReservas->buscar(codReserva.toStdString());
    if (res == nullptr) {
        QMessageBox::warning(this, "Error", "La reserva no existe.");
        return;
    }

    NodoAVL* nodoF = arbolFunciones->buscar(res->codigo_funcion);
    if (nodoF != nullptr) {
        Funcion funcionCancelar = nodoF->funcion;
        GestorJSON::cargarMatrizFuncion(funcionCancelar, salaCine);
        salaCine->cancelar(res->fila, res->columna);
        GestorJSON::persistirMatrizFuncion(funcionCancelar, salaCine);
        // Volvemos a cargar la función activa si es que la teníamos
        if(!funcionActiva.codigo_funcion.empty()) {
            GestorJSON::cargarMatrizFuncion(funcionActiva, salaCine);
        } else {
            salaCine->eliminarFuncion();
        }
    }
    tablaReservas->eliminar(codReserva.toStdString());
    
    // PERSISTENCIA FASE 2: Clientes y Reservas
    QString rutaClientes = QCoreApplication::applicationDirPath() + "/clientes.json";
    GestorJSON::persistirClientesYReservas(rutaClientes, arbolClientes, tablaReservas);

    QMessageBox::information(this, "Cancelada", "Reserva cancelada.");
    dibujarMatrizCliente();
}

void PanelCliente::on_btnVerHistorial_clicked() {
    QString info = QString("=== HISTORIAL DE COMPRAS (Desde Blockchain) ===\n"
                           "Cliente Activo: %1\n\n").arg(idClienteLogueado);

    int comprasEncontradas = 0;
    string idCli = idClienteLogueado.trimmed().toUpper().toStdString();

    if (blockchain != nullptr) {
        // 1. Mostrar transacciones pendientes en memoria (aún en cola para el próximo bloque)
        Transaccion* pend = blockchain->getTransaccionesPendientes();
        int cantPend = blockchain->getCantidadPendientes();
        bool cabeceraPendiente = false;

        for (int i = 0; i < cantPend; i++) {
            QString idT = QString::fromStdString(pend[i].id_cliente).trimmed().toUpper();
            if (idT == QString::fromStdString(idCli)) {
                if (!cabeceraPendiente) {
                    info += "--- Transacciones Recientes (En Cola Temporal para Minado) ---\n";
                    cabeceraPendiente = true;
                }
                comprasEncontradas++;
                info += QString("★ CÓDIGO TRANSACCIÓN: %1 ★\n"
                                "Código Reserva:     %2\n"
                                "Función:            %3\n"
                                "Asiento:            Fila %4, Columna %5\n"
                                "Monto:              Q%6\n"
                                "Método de Pago:     %7\n"
                                "Fecha de Pago:      %8\n"
                                "Estado Blockchain:  [En cola - se minará al llegar a 4 compras]\n"
                                "-------------------------------------------\n")
                            .arg(QString::fromStdString(pend[i].codigo_transaccion))
                            .arg(QString::fromStdString(pend[i].codigo_reserva))
                            .arg(QString::fromStdString(pend[i].codigo_funcion))
                            .arg(pend[i].fila)
                            .arg(pend[i].columna)
                            .arg(pend[i].monto, 0, 'f', 2)
                            .arg(QString::fromStdString(pend[i].metodo_pago))
                            .arg(QString::fromStdString(pend[i].fecha_pago));
            }
        }

        // 2. Mostrar transacciones registradas en bloques de la Blockchain
        Bloque* ultValido = blockchain->getUltimoBloqueValido();
        if (ultValido != nullptr) {
            info += QString("\n--- Transacciones Inmutables (Registradas en Bloques Válidos) ---\n"
                            "Último Bloque Válido: #%1 (Hash: %2...)\n\n")
                        .arg(ultValido->index)
                        .arg(QString::fromStdString(ultValido->hash).left(16));
        }

        Bloque* act = blockchain->getUltimoBloque();
        while (act) {
            for (int i = 0; i < act->cantidadTransacciones; i++) {
                const Transaccion& t = act->transacciones[i];
                QString idT = QString::fromStdString(t.id_cliente).trimmed().toUpper();
                if (idT == QString::fromStdString(idCli)) {
                    comprasEncontradas++;
                    QString estadoTx = act->esValido 
                        ? "CONFIRMADA E INMUTABLE (Bloque Válido)" 
                        : "ADVERTENCIA: Bloque comprometido en auditoría de integridad";
                    info += QString("★ CÓDIGO TRANSACCIÓN: %1 ★\n"
                                    "Bloque Asignado:    Bloque #%2 (Hash: %3...)\n"
                                    "Código Reserva:     %4\n"
                                    "Función:            %5\n"
                                    "Asiento:            Fila %6, Columna %7\n"
                                    "Monto:              Q%8\n"
                                    "Método de Pago:     %9\n"
                                    "Fecha de Pago:      %10\n"
                                    "Estado:             %11\n"
                                    "-------------------------------------------\n")
                                .arg(QString::fromStdString(t.codigo_transaccion))
                                .arg(act->index)
                                .arg(QString::fromStdString(act->hash).left(16))
                                .arg(QString::fromStdString(t.codigo_reserva))
                                .arg(QString::fromStdString(t.codigo_funcion))
                                .arg(t.fila)
                                .arg(t.columna)
                                .arg(t.monto, 0, 'f', 2)
                                .arg(QString::fromStdString(t.metodo_pago))
                                .arg(QString::fromStdString(t.fecha_pago))
                                .arg(estadoTx);
                }
            }
            act = act->siguiente;
        }
    }

    // 3. Fallback con reservas de la Tabla Hash si no se encontraron transacciones en blockchain
    if (comprasEncontradas == 0) {
        Cliente* c = arbolClientes ? arbolClientes->buscar(idCli) : nullptr;
        if (c != nullptr && c->cantidad_reservas > 0) {
            info += "(Mostrando reservas registradas en el sistema)\n\n";
            for (int i = 0; i < c->cantidad_reservas; i++) {
                string cod_reserva = c->codigos_reservas[i];
                Reserva* r = tablaReservas ? tablaReservas->buscar(cod_reserva) : nullptr;
                if (r != nullptr) {
                    comprasEncontradas++;
                    Transaccion txFallback;
                    int idxB = -1;
                    string hB = "";
                    bool txExiste = (blockchain != nullptr && blockchain->buscarTransaccion(r->codigo_reserva, txFallback, idxB, hB));
                    QString codTxMostrar = txExiste ? QString::fromStdString(txFallback.codigo_transaccion) : QString::fromStdString(r->codigo_reserva);

                    info += QString("★ CÓDIGO TRANSACCIÓN: %1 ★\n").arg(codTxMostrar);
                    info += "Código Reserva:     " + QString::fromStdString(r->codigo_reserva) + "\n";
                    info += "Función:            " + QString::fromStdString(r->codigo_funcion) + "\n";
                    info += "Asiento:            Fila " + QString::number(r->fila) + ", Columna " + QString::number(r->columna) + "\n";
                    info += "Fecha:              " + QString::fromStdString(r->fecha_reserva) + "\n";
                    info += "-------------------------------------------\n";
                }
            }
        }
    }

    if (comprasEncontradas == 0) {
        info += "No se encontraron compras ni reservas registradas para este cliente.";
    }

    QDialog dlg(this);
    dlg.setWindowTitle("Historial de Compras - Blockchain");
    dlg.resize(640, 480);
    dlg.setStyleSheet("QDialog { background-color: #1E1E2F; }");
    QVBoxLayout* layout = new QVBoxLayout(&dlg);

    QTextEdit* txt = new QTextEdit(&dlg);
    txt->setReadOnly(true);
    txt->setText(info);
    txt->setStyleSheet("font-family: 'Consolas', 'Courier New', monospace; font-size: 12px; background-color: #27293D; color: #00F2C3; border: 1px solid #1D8CF8; border-radius: 6px; padding: 12px; line-height: 1.4;");
    layout->addWidget(txt);

    QPushButton* btnCerrar = new QPushButton("Cerrar", &dlg);
    btnCerrar->setStyleSheet("background-color: #1D8CF8; color: white; font-weight: bold; font-size: 12px; padding: 8px; border-radius: 4px;");
    connect(btnCerrar, &QPushButton::clicked, &dlg, &QDialog::accept);
    layout->addWidget(btnCerrar);

    dlg.exec();
}

void PanelCliente::on_btnComprobante_clicked() {
    if (blockchain == nullptr) {
        QMessageBox::information(this, "Comprobante", "Módulo de Blockchain no conectado.");
        return;
    }

    string idCli = idClienteLogueado.trimmed().toUpper().toStdString();
    QStringList codigosUsuario;

    // 1. Recolectar transacciones pendientes del usuario en memoria
    Transaccion* pend = blockchain->getTransaccionesPendientes();
    for (int i = 0; i < blockchain->getCantidadPendientes(); i++) {
        QString idT = QString::fromStdString(pend[i].id_cliente).trimmed().toUpper();
        if (idT == QString::fromStdString(idCli)) {
            QString item = QString::fromStdString(pend[i].codigo_transaccion) + " (Función: " + 
                           QString::fromStdString(pend[i].codigo_funcion) + " - En Cola)";
            if (!codigosUsuario.contains(item)) codigosUsuario.append(item);
        }
    }

    // 2. Recolectar transacciones del usuario en todos los bloques de Blockchain
    Bloque* act = blockchain->getUltimoBloque();
    while (act) {
        for (int i = 0; i < act->cantidadTransacciones; i++) {
            QString idT = QString::fromStdString(act->transacciones[i].id_cliente).trimmed().toUpper();
            if (idT == QString::fromStdString(idCli)) {
                QString estadoTxt = act->esValido ? "" : " [Bloque Alterado]";
                QString item = QString::fromStdString(act->transacciones[i].codigo_transaccion) + 
                               " (Bloque #" + QString::number(act->index) + " - " + 
                               QString::fromStdString(act->transacciones[i].codigo_funcion) + estadoTxt + ")";
                if (!codigosUsuario.contains(item)) codigosUsuario.append(item);
            }
        }
        act = act->siguiente;
    }

    // 3. Si aún no hay en la lista, buscar en reservas registradas del cliente
    if (codigosUsuario.isEmpty()) {
        Cliente* c = arbolClientes ? arbolClientes->buscar(idCli) : nullptr;
        if (c != nullptr) {
            for (int i = 0; i < c->cantidad_reservas; i++) {
                string cod_reserva = c->codigos_reservas[i];
                Transaccion txF;
                int idxB = -1;
                string hB = "";
                if (blockchain->buscarTransaccion(cod_reserva, txF, idxB, hB)) {
                    QString item = QString::fromStdString(txF.codigo_transaccion) + " (Función: " + QString::fromStdString(txF.codigo_funcion) + ")";
                    if (!codigosUsuario.contains(item)) codigosUsuario.append(item);
                } else {
                    QString item = QString::fromStdString(cod_reserva) + " (Reserva)";
                    if (!codigosUsuario.contains(item)) codigosUsuario.append(item);
                }
            }
        }
    }

    QString codTrans = "";
    if (!codigosUsuario.isEmpty()) {
        bool ok;
        QString seleccion = QInputDialog::getItem(this, "Comprobante de Compra", 
                                                 "Seleccione su transacción de la lista (o presione Cancelar para escribirla manualmente):", 
                                                 codigosUsuario, 0, false, &ok);
        if (ok && !seleccion.isEmpty()) {
            codTrans = seleccion.split(" ").first().trimmed();
        }
    }

    if (codTrans.isEmpty()) {
        codTrans = QInputDialog::getText(this, "Comprobante de Transacción", 
                                         "Ingrese su Código de Transacción o Reserva (Ej: T1928842 o R_...):");
        if (codTrans.trimmed().isEmpty()) return;
    }

    Transaccion t;
    int indexBloque = -1;
    string hashBloque = "";

    bool encontrada = blockchain->buscarTransaccion(codTrans.trimmed().toStdString(), t, indexBloque, hashBloque);
    
    // Si no se encontró en blockchain pero existe en la tabla de reservas
    if (!encontrada) {
        Reserva* r = tablaReservas ? tablaReservas->buscar(codTrans.trimmed().toStdString()) : nullptr;
        if (r != nullptr) {
            t.codigo_transaccion = r->codigo_reserva;
            t.codigo_reserva = r->codigo_reserva;
            t.id_cliente = idClienteLogueado.toStdString();
            t.codigo_funcion = r->codigo_funcion;
            t.fila = r->fila;
            t.columna = r->columna;
            t.monto = 45.0;
            t.metodo_pago = "Tarjeta/Efectivo";
            t.fecha_pago = r->fecha_reserva;
            t.estado = "RESERVA REGISTRADA";
            indexBloque = -2;
            encontrada = true;
        }
    }

    if (!encontrada) {
        QMessageBox::warning(this, "No encontrada", 
            "No se encontró la transacción o reserva '" + codTrans + "' en los registros de la Blockchain.");
        return;
    }

    QString comprobante = "========================================================\n";
    comprobante += "             CINEMA USAC - COMPROBANTE OFICIAL          \n";
    comprobante += "========================================================\n\n";
    comprobante += " Código Transacción: " + QString::fromStdString(t.codigo_transaccion) + "\n";
    comprobante += " Código Reserva:     " + QString::fromStdString(t.codigo_reserva) + "\n";
    comprobante += " ID Cliente:         " + QString::fromStdString(t.id_cliente) + "\n";
    comprobante += " Código Función:     " + QString::fromStdString(t.codigo_funcion) + "\n";
    comprobante += " Asiento Reservado:  Fila " + QString::number(t.fila) + ", Columna " + QString::number(t.columna) + "\n";
    comprobante += " Monto Pagado:       Q" + QString::number(t.monto, 'f', 2) + "\n";
    comprobante += " Método de Pago:     " + QString::fromStdString(t.metodo_pago) + "\n";
    comprobante += " Fecha de Pago:      " + QString::fromStdString(t.fecha_pago) + "\n";
    comprobante += " Estado:             " + QString::fromStdString(t.estado) + "\n\n";
    comprobante += "--------------------------------------------------------\n";
    comprobante += " INFORMACIÓN CRIPTOGRÁFICA DE BLOCKCHAIN:\n";
    if (indexBloque >= 0) {
        Bloque* bEncontrado = blockchain->buscarBloquePorIndex(indexBloque);
        bool bValido = (bEncontrado != nullptr && bEncontrado->esValido);
        comprobante += " Registrada en:      Bloque #" + QString::number(indexBloque) + (bValido ? " [Íntegro/Válido]\n" : " [ADVERTENCIA: Bloque Comprometido]\n");
        comprobante += " Hash del Bloque:    " + QString::fromStdString(hashBloque) + "\n";
        comprobante += " Integridad:         " + QString(bValido ? "VÁLIDA (Prueba PoW y Merkle verificadas)\n" : "COMPROMETIDA (Fallo en auditoría de Hash/Merkle)\n");
    } else if (indexBloque == -1) {
        comprobante += " Estado en Cadena:   En cola temporal (esperando minado al acumular 4 compras)\n";
    } else {
        comprobante += " Estado en Cadena:   Registrada en Tabla Hash del Sistema\n";
    }
    comprobante += "========================================================\n";

    QDialog dlg(this);
    dlg.setWindowTitle("Comprobante Oficial - " + QString::fromStdString(t.codigo_transaccion));
    dlg.resize(600, 480);
    dlg.setStyleSheet("QDialog { background-color: #1E1E2F; }");
    QVBoxLayout* layout = new QVBoxLayout(&dlg);

    QTextEdit* txt = new QTextEdit(&dlg);
    txt->setReadOnly(true);
    txt->setText(comprobante);
    txt->setStyleSheet("font-family: 'Consolas', 'Courier New', monospace; font-size: 12px; background-color: #27293D; color: #00F2C3; border: 1px solid #00F2C3; border-radius: 6px; padding: 14px; line-height: 1.4;");
    layout->addWidget(txt);

    QPushButton* btnCerrar = new QPushButton("Cerrar Comprobante", &dlg);
    btnCerrar->setStyleSheet("background-color: #00F2C3; color: #1E1E2F; font-weight: bold; font-size: 12px; padding: 8px; border-radius: 4px;");
    connect(btnCerrar, &QPushButton::clicked, &dlg, &QDialog::accept);
    layout->addWidget(btnCerrar);

    dlg.exec();
}

void PanelCliente::on_btnEditarPerfil_clicked() {
    Cliente* c = arbolClientes->buscar(idClienteLogueado.toStdString());
    if (c == nullptr) return;

    QString nuevoNom = QInputDialog::getText(this, "Editar", "Nuevo Nombre:", QLineEdit::Normal, QString::fromStdString(c->nombre));
    QString nuevoPass = QInputDialog::getText(this, "Editar", "Nueva Contraseña:", QLineEdit::Normal, QString::fromStdString(c->password));

    if (!nuevoNom.isEmpty()) c->nombre = nuevoNom.toStdString();
    if (!nuevoPass.isEmpty()) c->password = nuevoPass.toStdString();
    QMessageBox::information(this, "Éxito", "Perfil actualizado.");
}

void PanelCliente::on_btnCerrarSesion_clicked() {
    emit salirAlLogin();
}

// === PROMOCIONES Y SOLICITUDES (INTACTAS DE FASE 1) ===
void PanelCliente::on_listaPromosCliente_itemClicked(QListWidgetItem *item) {
    ui->listaBeneficiosCliente->clear();
    QString codPromo = item->text().split(" - ").first();
    if(listaPromos == nullptr || listaPromos->primero == nullptr) return;

    NodoPromocion* aux = listaPromos->primero;
    do {
        if(aux->promocion.codigo == codPromo.toStdString()) {
            NodoBeneficio* auxBen = aux->promocion.beneficios->primero;
            while(auxBen != nullptr) {
                QString textoBen = QString::fromStdString("[" + auxBen->beneficio.tipo + "] " + auxBen->beneficio.descripcion);
                ui->listaBeneficiosCliente->addItem(textoBen);
                auxBen = auxBen->siguiente;
            }
            break;
        }
        aux = aux->siguiente;
    } while (aux != listaPromos->primero);
}

void PanelCliente::on_btnCrearSolicitud_clicked() {
    Cliente* cliente = arbolClientes->buscar(idClienteLogueado.toStdString());
    if (cliente == nullptr) return;

    QStringList tipos = {"Cumpleaños", "Aniversario", "Queja", "Sugerencia"};
    QString tipo = QInputDialog::getItem(this, "Nueva Solicitud", "Tipo:", tipos, 0, false);
    if(tipo.isEmpty()) return; // Si cancela

    QString descripcion = QInputDialog::getText(this, "Nueva Solicitud", "Descripción:");
    if(descripcion.trimmed().isEmpty()) return; // Si deja vacio

    QString fecha = QDate::currentDate().toString("yyyy-MM-dd");

    // Extraemos nombre y telefono directamente del cliente logueado
    listaSolicitudes->registrarSolicitud(cliente->nombre, cliente->telefono, tipo.toStdString(), descripcion.toStdString(), fecha.toStdString());
    QMessageBox::information(this, "Enviado", "Su solicitud ha sido registrada correctamente con su número de teléfono: " + QString::fromStdString(cliente->telefono));
}

void PanelCliente::on_btnConsultarSolicitud_clicked() {
    Cliente* cliente = arbolClientes->buscar(idClienteLogueado.toStdString());
    if (cliente == nullptr) return;
    
    QString telefono = QString::fromStdString(cliente->telefono);

    if (listaSolicitudes == nullptr || listaSolicitudes->primero == nullptr) {
        QMessageBox::warning(this, "Aviso", "No hay solicitudes.");
        return;
    }

    NodoSolicitud* aux = listaSolicitudes->primero;
    bool encontrada = false;
    QString resultados = "--- Sus Solicitudes ---\n\n";
    do {
        if (aux->solicitud.telefono == telefono.toStdString()) {
            resultados += "No: " + QString::number(aux->solicitud.id) + "\n";
            resultados += "Tipo: " + QString::fromStdString(aux->solicitud.tipo) + "\n";
            resultados += "Descripción: " + QString::fromStdString(aux->solicitud.descripcion) + "\n";
            resultados += "Fecha: " + QString::fromStdString(aux->solicitud.fecha) + "\n";
            resultados += "ESTADO: " + QString::fromStdString(aux->solicitud.estado) + "\n";
            resultados += "----------------------------\n";
            encontrada = true;
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    if (encontrada) QMessageBox::information(this, "Estado", resultados);
    else QMessageBox::warning(this, "No Encontrada", "Sin resultados.");
}