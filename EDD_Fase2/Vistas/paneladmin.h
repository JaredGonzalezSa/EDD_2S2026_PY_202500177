#ifndef PANELADMIN_H
#define PANELADMIN_H

#include <QWidget>
#include <QTableWidgetItem>
#include <QListWidgetItem>
#include "Estructuras/arbolbst.h"
#include "Estructuras/listapromociones.h"
#include "Estructuras/listasolicitudes.h"
#include "Estructuras/matrizdispersa.h"
#include <QDate>
#include <fstream>
#include <QCoreApplication> // Para obtener la ruta dinámica sin importar la PC


namespace Ui {
class PanelAdmin;
}

class PanelAdmin : public QWidget {
    Q_OBJECT

public:
    explicit PanelAdmin(QWidget *parent = nullptr);
    ~PanelAdmin();

    void refrescarInterfaz(); // NUEVO: Para actualizar al entrar

    ArbolBST *arbolCartelera;
    ListaPromociones *listaPromos;
    ListaSolicitudes *listaSolicitudes; // NUEVO backend
    MatrizDispersa *salaCine;
signals:
    void salirAlLogin(); // NUEVO: La señal que emitiremos

private slots:
    void on_btnCargaMasiva_clicked();
    void on_btnAgregarPromo_clicked();
    void on_btnAgregarBeneficio_clicked();
    void on_listaVisualPromos_itemClicked(QListWidgetItem *item);


    void on_btnAceptarSolicitud_clicked();
    void on_btnRechazarSolicitud_clicked();
    void on_btnCrearSala_clicked();
    void on_btnAgregarPelicula_clicked();
    void on_btnEliminarPelicula_clicked();
    void on_btnLiberarAsiento_clicked();
    void on_btnCerrarSesion_clicked();

    void on_btnReporteCartelera_clicked();
    void on_btnReporteSolicitudes_clicked();
    void on_btnReportePromociones_clicked();
    void on_btnReporteMatriz_clicked();
    void on_btnEliminarFuncion_clicked();

private:
    Ui::PanelAdmin *ui;

    void actualizarTabla();
    void inordenTabla(NodoBST* nodo, int& fila);
    void actualizarListaPromos();

    // NUEVO Método actualizador
    void actualizarPanelSolicitudes();
    void dibujarMatriz();

    void escribirNodoDOT(NodoBST* nodo, std::ofstream& archivo);
    void mostrarVisorImagen(QString rutaImagen); // <<< NUEVA FUNCIÓN
};

#endif // PANELADMIN_H