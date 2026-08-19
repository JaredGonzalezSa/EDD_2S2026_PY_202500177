#include "paneladmin.h"
#include "ui_paneladmin.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QInputDialog>
#include <QStringList>

PanelAdmin::PanelAdmin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelAdmin)
{
    ui->setupUi(this);

    arbolCartelera = new ArbolBST();
    listaPromos = new ListaPromociones();
    listaSolicitudes = new ListaSolicitudes(); // Inicializamos la lista
    //---------------matriz
    listaSolicitudes = new ListaSolicitudes();
    salaCine = new MatrizDispersa(); // Inicializamos la matriz dispersa

    // Configuracion estetica de la tabla de la sala (Mapa de Asientos)
    ui->tablaSala->setEditTriggers(QAbstractItemView::NoEditTriggers); // Solo lectura
    ui->tablaSala->horizontalHeader()->setDefaultSectionSize(70); // Asientos cuadrados
    ui->tablaSala->verticalHeader()->setDefaultSectionSize(70);

    // Datos de prueba ("quemados") simulando que clientes ya hicieron peticiones
    listaSolicitudes->registrarSolicitud("Juan Perez", "12345678", "Cumpleaños", "Reserva de sala para 20 ninos", "2026-10-15");
    listaSolicitudes->registrarSolicitud("Ana Lopez", "87654321", "Queja", "Duda sobre el combo familiar", "2026-08-18");

    // Configuramos la tabla
    ui->tablaCartelera->setColumnCount(8);
    QStringList headers = {"CÓDIGO", "TÍTULO", "GÉNERO", "DURACIÓN", "CLASIF", "IDIOMA", "ESTRENO", "FIN"};
    ui->tablaCartelera->setHorizontalHeaderLabels(headers);
    ui->tablaCartelera->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tablaCartelera->setEditTriggers(QAbstractItemView::NoEditTriggers);

    // Llamamos a la funcion para pintar la primera solicitud
    actualizarPanelSolicitudes();
}

PanelAdmin::~PanelAdmin() {
    delete ui;
    delete arbolCartelera;
    delete listaPromos;
    delete listaSolicitudes; // Liberamos memoria
    delete salaCine;
}

// ==========================================================
// MÓDULO DE CARTELERA (BST)
// ==========================================================

void PanelAdmin::on_btnCargaMasiva_clicked() {
    QString rutaArchivo = QFileDialog::getOpenFileName(this, "Seleccionar Archivo CSV", "", "CSV Files (*.csv)");

    if(!rutaArchivo.isEmpty()) {
        arbolCartelera->cargarDesdeCSV(rutaArchivo.toStdString());
        QMessageBox::information(this, "Éxito", "Carga masiva completada.");
        actualizarTabla();
    }
}

void PanelAdmin::actualizarTabla() {
    ui->tablaCartelera->setRowCount(0);
    int filaActual = 0;
    inordenTabla(arbolCartelera->raiz, filaActual);
}

void PanelAdmin::inordenTabla(NodoBST* nodo, int& fila) {
    if (nodo != nullptr) {
        inordenTabla(nodo->izquierdo, fila);

        ui->tablaCartelera->insertRow(fila);
        ui->tablaCartelera->setItem(fila, 0, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.codigo)));
        ui->tablaCartelera->setItem(fila, 1, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.titulo)));
        ui->tablaCartelera->setItem(fila, 2, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.genero)));
        ui->tablaCartelera->setItem(fila, 3, new QTableWidgetItem(QString::number(nodo->pelicula.duracion) + " min"));
        ui->tablaCartelera->setItem(fila, 4, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.clasificacion)));
        ui->tablaCartelera->setItem(fila, 5, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.idioma)));
        ui->tablaCartelera->setItem(fila, 6, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_estreno)));
        ui->tablaCartelera->setItem(fila, 7, new QTableWidgetItem(QString::fromStdString(nodo->pelicula.fecha_fin)));
        fila++;

        inordenTabla(nodo->derecho, fila);
    }
}

// ==========================================================
// MÓDULO DE PROMOCIONES Y BENEFICIOS
// ==========================================================

void PanelAdmin::on_btnAgregarPromo_clicked() {
    QString cod = QInputDialog::getText(this, "Nueva Promoción", "Código de la Promoción (Ej: Promo_01):");
    if(cod.isEmpty()) return;

    QString nom = QInputDialog::getText(this, "Nueva Promoción", "Nombre (Ej: Martes Locura):");
    QString vig = QInputDialog::getText(this, "Nueva Promoción", "Vigencia:");
    QString dias = QInputDialog::getText(this, "Nueva Promoción", "Días aplicables:");

    Promocion nuevaPromo(cod.toStdString(), nom.toStdString(), vig.toStdString(), dias.toStdString());
    listaPromos->insertar(nuevaPromo);

    actualizarListaPromos();
}

void PanelAdmin::on_btnAgregarBeneficio_clicked() {
    if(ui->listaVisualPromos->currentItem() == nullptr) {
        QMessageBox::warning(this, "Atención", "Debe seleccionar una promoción de la lista primero.");
        return;
    }

    QString textoSeleccionado = ui->listaVisualPromos->currentItem()->text();
    QString codPromo = textoSeleccionado.split(" - ").first();

    QString tipo = QInputDialog::getText(this, "Nuevo Beneficio", "Tipo (Ej: Descuento, Combo):");
    if(tipo.isEmpty()) return;

    QString desc = QInputDialog::getText(this, "Nuevo Beneficio", "Descripción:");
    QString val = QInputDialog::getText(this, "Nuevo Beneficio", "Valor (Ej: 5%, NA):");

    Beneficio nuevoBen(tipo.toStdString(), desc.toStdString(), val.toStdString());
    listaPromos->agregarBeneficioAPromocion(codPromo.toStdString(), nuevoBen);

    QMessageBox::information(this, "Éxito", "Beneficio agregado correctamente.");
    on_listaVisualPromos_itemClicked(ui->listaVisualPromos->currentItem());
}

void PanelAdmin::actualizarListaPromos() {
    ui->listaVisualPromos->clear();

    if(listaPromos->primero == nullptr) return;

    NodoPromocion* aux = listaPromos->primero;
    do {
        QString itemVisual = QString::fromStdString(aux->promocion.codigo + " - " + aux->promocion.nombre);
        ui->listaVisualPromos->addItem(itemVisual);
        aux = aux->siguiente;
    } while (aux != listaPromos->primero);
}

void PanelAdmin::on_listaVisualPromos_itemClicked(QListWidgetItem *item) {
    ui->listaVisualBeneficios->clear();

    QString codPromo = item->text().split(" - ").first();

    NodoPromocion* aux = listaPromos->primero;
    if(aux == nullptr) return;

    do {
        if(aux->promocion.codigo == codPromo.toStdString()) {
            NodoBeneficio* auxBen = aux->promocion.beneficios->primero;
            while(auxBen != nullptr) {
                QString textoBen = QString::fromStdString("[" + auxBen->beneficio.tipo + "] " + auxBen->beneficio.descripcion);
                ui->listaVisualBeneficios->addItem(textoBen);
                auxBen = auxBen->siguiente;
            }
            break;
        }
        aux = aux->siguiente;
    } while (aux != listaPromos->primero);
}





// ==========================================================
// MÓDULO DE SOLICITUDES ESPECIALES
// ==========================================================

void PanelAdmin::actualizarPanelSolicitudes() {
    if (listaSolicitudes->primero == nullptr) {
        ui->lblDetalleSolicitud->setText("No hay solicitudes en el sistema.");
        ui->lblTotalSolicitudes->setText("Pendientes: 0");
        ui->btnAceptarSolicitud->setEnabled(false);
        ui->btnRechazarSolicitud->setEnabled(false);
        return;
    }

    int cantidadPendientes = 0;
    NodoSolicitud* primeraPendiente = nullptr;
    NodoSolicitud* aux = listaSolicitudes->primero;

    // Recorremos la Lista Circular Doblemente Enlazada
    do {
        if (aux->solicitud.estado == "Pendiente") {
            cantidadPendientes++;
            if (primeraPendiente == nullptr) {
                primeraPendiente = aux; // Capturamos solo la primera
            }
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    ui->lblTotalSolicitudes->setText("Pendientes: " + QString::number(cantidadPendientes));

    // Reflejamos en la Interfaz
    if (primeraPendiente != nullptr) {
        QString detalle = "ID Solicitud: " + QString::number(primeraPendiente->solicitud.id) + "\n\n" +
                          "Cliente: " + QString::fromStdString(primeraPendiente->solicitud.nombre) + "\n" +
                          "Teléfono: " + QString::fromStdString(primeraPendiente->solicitud.telefono) + "\n" +
                          "Tipo: " + QString::fromStdString(primeraPendiente->solicitud.tipo) + "\n" +
                          "Descripción: " + QString::fromStdString(primeraPendiente->solicitud.descripcion);

        ui->lblDetalleSolicitud->setText(detalle);
        ui->btnAceptarSolicitud->setEnabled(true);
        ui->btnRechazarSolicitud->setEnabled(true);
    } else {
        ui->lblDetalleSolicitud->setText("Todas las solicitudes han sido procesadas.");
        ui->btnAceptarSolicitud->setEnabled(false);
        ui->btnRechazarSolicitud->setEnabled(false);
    }
}

void PanelAdmin::on_btnAceptarSolicitud_clicked() {
    NodoSolicitud* aux = listaSolicitudes->primero;
    if (aux == nullptr) return;

    do {
        if (aux->solicitud.estado == "Pendiente") {
            aux->solicitud.estado = "Atendida"; // Cambiamos el estado
            QMessageBox::information(this, "Atendida", "La solicitud pasó a estado 'Atendida'.");
            break; // Rompemos para afectar solo a una
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    actualizarPanelSolicitudes(); // Recarga la UI buscando la siguiente
}

void PanelAdmin::on_btnRechazarSolicitud_clicked() {
    NodoSolicitud* aux = listaSolicitudes->primero;
    if (aux == nullptr) return;

    do {
        if (aux->solicitud.estado == "Pendiente") {
            aux->solicitud.estado = "Rechazada"; // Cambiamos el estado
            QMessageBox::information(this, "Rechazada", "La solicitud ha sido rechazada.");
            break;
        }
        aux = aux->siguiente;
    } while (aux != listaSolicitudes->primero);

    actualizarPanelSolicitudes(); // Recarga la UI buscando la siguiente
}


// ==========================================================
// MÓDULO DE SALA DE CINE (MATRIZ DISPERSA)
// ==========================================================

void PanelAdmin::on_btnCrearSala_clicked() {
    // Pedimos las dimensiones con ventanas emergentes
    int filas = QInputDialog::getInt(this, "Configurar Sala", "Cantidad de Filas (Ej: 10):", 10, 1, 100);
    int columnas = QInputDialog::getInt(this, "Configurar Sala", "Cantidad de Columnas (Ej: 10):", 10, 1, 100);

    // Mandamos la orden a nuestra estructura de datos en C++
    salaCine->crearFuncion(filas, columnas);

    QMessageBox::information(this, "Sala Creada", "Se ha generado la matriz de " + QString::number(filas) + "x" + QString::number(columnas));

    // Dibujamos el mapa visual
    dibujarMatriz();
}

void PanelAdmin::dibujarMatriz() {
    ui->tablaSala->clear(); // Limpiamos cualquier dibujo anterior

    // Ajustamos el tamaño del Widget al tamaño de la matriz
    ui->tablaSala->setRowCount(salaCine->totalFilas);
    ui->tablaSala->setColumnCount(salaCine->totalColumnas);

    // Ponemos los números 1, 2, 3... en las cabeceras de las filas y columnas
    QStringList headersCol, headersRow;
    for(int i = 1; i <= salaCine->totalColumnas; i++) headersCol << QString::number(i);
    for(int i = 1; i <= salaCine->totalFilas; i++) headersRow << QString::number(i);

    ui->tablaSala->setHorizontalHeaderLabels(headersCol);
    ui->tablaSala->setVerticalHeaderLabels(headersRow);

    // PASO 1: Pintar toda la sala como "Libre" (Verde)
    for(int f = 0; f < salaCine->totalFilas; f++) {
        for(int c = 0; c < salaCine->totalColumnas; c++) {
            QTableWidgetItem *asientoVacio = new QTableWidgetItem("Libre");
            asientoVacio->setBackground(QColor("#4CAF50")); // Verde éxito
            asientoVacio->setForeground(QColor("white")); // Texto blanco
            asientoVacio->setTextAlignment(Qt::AlignCenter);
            ui->tablaSala->setItem(f, c, asientoVacio);
        }
    }

    // PASO 2: Recorrer nuestra Matriz Dispersa y sobreescribir de "Ocupado" (Rojo) los nodos existentes
    if(salaCine->raiz != nullptr) {
        NodoMatriz* auxFila = salaCine->raiz->abajo;
        while(auxFila != nullptr) {
            NodoMatriz* auxCol = auxFila->derecha;
            while(auxCol != nullptr) {
                // NOTA: La matriz dispersa maneja índices 1, 2, 3...
                // Pero el QTableWidget maneja índices 0, 1, 2... por eso restamos 1
                QTableWidgetItem *asientoOcupado = new QTableWidgetItem(QString::fromStdString(auxCol->cliente));
                asientoOcupado->setBackground(QColor("#E50914")); // Rojo Netflix
                asientoOcupado->setForeground(QColor("white"));
                asientoOcupado->setTextAlignment(Qt::AlignCenter);

                ui->tablaSala->setItem(auxFila->fila - 1, auxCol->columna - 1, asientoOcupado);

                auxCol = auxCol->derecha;
            }
            auxFila = auxFila->abajo;
        }
    }
}






