#include "panelcliente.h"
#include "ui_panelcliente.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QStringList>
#include <QDate>
#include <QDateTime>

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

void PanelCliente::setEstructuras(ArbolBST* bst, ArbolAVL* avl, ArbolB* b, TablaHash* hash, MatrizDispersa* sala, ListaPromociones* promos, ListaSolicitudes* sol, GrafoSedes* grafo) {
    this->arbolCartelera = bst;
    this->arbolFunciones = avl;
    this->arbolClientes = b;
    this->tablaReservas = hash;
    this->salaCine = sala;
    this->listaPromos = promos;
    this->listaSolicitudes = sol;
    this->grafoSedes = grafo;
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

    QString fechaActual = QDate::currentDate().toString("yyyy-MM-dd");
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
    
    // PERSISTENCIA FASE 2: CLientes y Reservas
    QString rutaClientes = QCoreApplication::applicationDirPath() + "/clientes.json";
    GestorJSON::persistirClientesYReservas(rutaClientes, arbolClientes, tablaReservas);

    QMessageBox::information(this, "Éxito", "¡Reserva Confirmada!\nCódigo: " + codReserva);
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
    Cliente* c = arbolClientes->buscar(idClienteLogueado.toStdString());
    if (c == nullptr || c->cantidad_reservas == 0) {
        QMessageBox::information(this, "Historial", "No tienes reservas registradas.");
        return;
    }

    QString info = "--- Tu Historial ---\n\n";
    for (int i = 0; i < c->cantidad_reservas; i++) {
        string cod_reserva = c->codigos_reservas[i];
        Reserva* r = tablaReservas->buscar(cod_reserva);
        if (r != nullptr) {
            info += "Código: " + QString::fromStdString(r->codigo_reserva) + "\n";
            info += "Función: " + QString::fromStdString(r->codigo_funcion) + "\n";
            info += "Asiento: [" + QString::number(r->fila) + "][" + QString::number(r->columna) + "]\n";
            info += "----------------------------\n";
        }
    }
    QMessageBox::information(this, "Mis Reservas", info);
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