#ifndef PANELADMIN_H
#define PANELADMIN_H

#include <QWidget>
#include <QTableWidgetItem>
#include <QListWidgetItem>
#include "Estructuras/arbolbst.h"
#include "Estructuras/listapromociones.h"
#include "Estructuras/listasolicitudes.h" // NUEVO
#include "Estructuras/matrizdispersa.h" // NUEVO
#include <QDate>


namespace Ui {
class PanelAdmin;
}

class PanelAdmin : public QWidget {
    Q_OBJECT

public:
    explicit PanelAdmin(QWidget *parent = nullptr);
    ~PanelAdmin();

private slots:
    void on_btnCargaMasiva_clicked();
    void on_btnAgregarPromo_clicked();
    void on_btnAgregarBeneficio_clicked();
    void on_listaVisualPromos_itemClicked(QListWidgetItem *item);

    // NUEVOS Eventos de Solicitudes
    void on_btnAceptarSolicitud_clicked();
    void on_btnRechazarSolicitud_clicked();

    void on_btnCrearSala_clicked();

    void on_btnAgregarPelicula_clicked();
    void on_btnEliminarPelicula_clicked();
    void on_btnLiberarAsiento_clicked();

private:
    Ui::PanelAdmin *ui;
    ArbolBST *arbolCartelera;
    ListaPromociones *listaPromos;
    ListaSolicitudes *listaSolicitudes; // NUEVO backend
    MatrizDispersa *salaCine;

    void actualizarTabla();
    void inordenTabla(NodoBST* nodo, int& fila);
    void actualizarListaPromos();

    // NUEVO Método actualizador
    void actualizarPanelSolicitudes();
    void dibujarMatriz();
};

#endif // PANELADMIN_H
