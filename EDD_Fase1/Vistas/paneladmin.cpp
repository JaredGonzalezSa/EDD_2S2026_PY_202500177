#include "paneladmin.h"
#include "ui_paneladmin.h"
#include <QFileDialog>
#include <QMessageBox>

PanelAdmin::PanelAdmin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelAdmin)
{
    ui->setupUi(this);

    // Inicializamos nuestro árbol en memoria
    arbolCartelera = new ArbolBST();

    // Configuramos la tabla
    ui->tablaCartelera->setColumnCount(8);
    QStringList headers = {"CÓDIGO", "TÍTULO", "GÉNERO", "DURACIÓN", "CLASIF", "IDIOMA", "ESTRENO", "FIN"};
    ui->tablaCartelera->setHorizontalHeaderLabels(headers);
    ui->tablaCartelera->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tablaCartelera->setEditTriggers(QAbstractItemView::NoEditTriggers); // Solo lectura
}

PanelAdmin::~PanelAdmin() {
    delete ui;
}

void PanelAdmin::on_btnCargaMasiva_clicked() {
    // Abrir explorador de archivos nativo de Windows
    QString rutaArchivo = QFileDialog::getOpenFileName(this, "Seleccionar Archivo CSV", "", "CSV Files (*.csv)");

    if(!rutaArchivo.isEmpty()) {
        // Pasamos la ruta a std::string para nuestro método en C++
        arbolCartelera->cargarDesdeCSV(rutaArchivo.toStdString());

        QMessageBox::information(this, "Éxito", "Carga masiva completada.");

        // Refrescamos la interfaz
        actualizarTabla();
    }
}

void PanelAdmin::actualizarTabla() {
    ui->tablaCartelera->setRowCount(0); // Limpiar tabla
    int filaActual = 0;

    // Iniciamos el recorrido inorden para llenar la tabla
    inordenTabla(arbolCartelera->raiz, filaActual);
}

void PanelAdmin::inordenTabla(NodoBST* nodo, int& fila) {
    if (nodo != nullptr) {
        // Primero Izquierda
        inordenTabla(nodo->izquierdo, fila);

        // Luego Raíz (Insertar en la tabla)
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

        // Finalmente Derecha
        inordenTabla(nodo->derecho, fila);
    }
}