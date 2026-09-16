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

void PanelCliente::setEstructuras(ArbolBST* bst, ArbolAVL* avl, ArbolB* b, TablaHash* hash, MatrizDispersa* sala, ListaPromociones* promos, ListaSolicitudes* sol) {
    this->arbolCartelera = bst;
    this->arbolFunciones = avl;
    this->arbolClientes = b;
    this->tablaReservas = hash;
    this->salaCine = sala;
    this->listaPromos = promos;
    this->listaSolicitudes = sol;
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

NodoBST* PanelCliente::buscarPeliculaRecursivo(NodoBST* nodo, string codigo) {
    if (nodo == nullptr || nodo->pelicula.codigo == codigo) return nodo;
    if (codigo < nodo->pelicula.codigo) return buscarPeliculaRecursivo(nodo->izquierdo, codigo);
    else return buscarPeliculaRecursivo(nodo->derecho, codigo);
}

void PanelCliente::on_btnBuscarPelicula_clicked() {
    QString codBuscado = ui->txtBuscarPelicula->text();
    if(codBuscado.isEmpty()) return;
    NodoBST* resultado = buscarPeliculaRecursivo(arbolCartelera->raiz, codBuscado.toStdString());
    if (resultado != nullptr) {
        QString info = "Código: " + QString::fromStdString(resultado->pelicula.codigo) + "\nTítulo: " + QString::fromStdString(resultado->pelicula.titulo);
        QMessageBox::information(this, "Detalles de la Película", info);
    } else {
        QMessageBox::warning(this, "No Encontrada", "No existe la película.");
    }
}

// === RESERVAS Y HASH (FASE 2) ===
void PanelCliente::on_btnReservarAsiento_clicked() {
    QString codFuncion = QInputDialog::getText(this, "Seleccionar Función", "Ingrese el Código de la Función (Ej: F001):");
    if(codFuncion.isEmpty()) return;

    NodoAVL* nodoF = arbolFunciones->buscar(codFuncion.toStdString());
    if (nodoF == nullptr) {
        QMessageBox::warning(this, "Error", "La función no existe.");
        return;
    }

    funcionActiva = nodoF->funcion;
    GestorJSON::cargarMatrizFuncion(funcionActiva, salaCine);
    dibujarMatrizCliente();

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
    QString codReserva = QInputDialog::getText(this, "Cancelar Reserva", "Ingrese su Código de Reserva (Ej: R_...):");
    if(codReserva.isEmpty()) return;

    Reserva* res = tablaReservas->buscar(codReserva.toStdString());
    if (res == nullptr) {
        QMessageBox::warning(this, "Error", "La reserva no existe.");
        return;
    }

    Cliente* cliente = arbolClientes->buscar(idClienteLogueado.toStdString());
    bool esSuya = false;
    for (int i = 0; i < cliente->cantidad_reservas; i++) {
        if (cliente->codigos_reservas[i] == codReserva.toStdString()) {
            esSuya = true;
            break;
        }
    }
    if (!esSuya) {
        QMessageBox::critical(this, "Denegado", "Esta reserva no le pertenece.");
        return;
    }

    NodoAVL* nodoF = arbolFunciones->buscar(res->codigo_funcion);
    if (nodoF != nullptr) {
        funcionActiva = nodoF->funcion;
        GestorJSON::cargarMatrizFuncion(funcionActiva, salaCine);
        salaCine->cancelar(res->fila, res->columna);
        GestorJSON::persistirMatrizFuncion(funcionActiva, salaCine);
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
    QString nombre = QInputDialog::getText(this, "Nueva Solicitud", "Su Nombre:");
    if(nombre.isEmpty()) return;
    QString telefono = QInputDialog::getText(this, "Nueva Solicitud", "Teléfono:");
    QStringList tipos = {"Cumpleaños", "Aniversario", "Queja", "Sugerencia"};
    QString tipo = QInputDialog::getItem(this, "Nueva Solicitud", "Tipo:", tipos, 0, false);
    QString descripcion = QInputDialog::getText(this, "Nueva Solicitud", "Descripción:");
    QString fecha = QDate::currentDate().toString("yyyy-MM-dd");

    listaSolicitudes->registrarSolicitud(nombre.toStdString(), telefono.toStdString(), tipo.toStdString(), descripcion.toStdString(), fecha.toStdString());
    QMessageBox::information(this, "Enviado", "Solicitud registrada.");
}

void PanelCliente::on_btnConsultarSolicitud_clicked() {
    QString telefono = QInputDialog::getText(this, "Consultar", "Ingrese su teléfono:");
    if(telefono.isEmpty()) return;

    if (listaSolicitudes == nullptr || listaSolicitudes->primero == nullptr) {
        QMessageBox::warning(this, "Aviso", "No hay solicitudes.");
        return;
    }

    NodoSolicitud* aux = listaSolicitudes->primero;
    bool encontrada = false;
    QString resultados = "--- Sus Solicitudes ---\n\n";
    do {
        if (aux->solicitud.telefono == telefono.toStdString()) {
            resultados += "No: " + QString::number(aux->solicitud.id) + " | ESTADO: " + QString::fromStdString(aux->solicitud.estado) + "\n";
            encontrada = true;
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    if (encontrada) QMessageBox::information(this, "Estado", resultados);
    else QMessageBox::warning(this, "No Encontrada", "Sin resultados.");
}