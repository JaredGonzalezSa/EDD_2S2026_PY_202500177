#ifndef PANELCLIENTE_H
#define PANELCLIENTE_H

#include <QWidget>
#include <QTableWidgetItem>
#include <QListWidgetItem> //new library
#include "Estructuras/arbolbst.h"
#include "Estructuras/listapromociones.h"
#include "Estructuras/listasolicitudes.h"
#include "Estructuras/matrizdispersa.h"

namespace Ui {
class PanelCliente;
}

class PanelCliente : public QWidget {
    Q_OBJECT

public:
    explicit PanelCliente(QWidget *parent = nullptr);
    ~PanelCliente();

    void setEstructuras(ArbolBST* arbol, ListaPromociones* promos, ListaSolicitudes* sol, MatrizDispersa* sala);
    void refrescarInterfaz();

signals:
    void salirAlLogin();

private slots:
    void on_btnBuscarPelicula_clicked();
    void on_btnReservarAsiento_clicked();
    void on_btnCancelarReserva_clicked();
    void on_btnCerrarSesion_clicked();

    // NUEVOS SLOTS
    void on_listaPromosCliente_itemClicked(QListWidgetItem *item);
    void on_btnCrearSolicitud_clicked();
    void on_btnConsultarSolicitud_clicked();

private:
    Ui::PanelCliente *ui;

    ArbolBST *arbolCartelera;
    ListaPromociones *listaPromos;
    ListaSolicitudes *listaSolicitudes;
    MatrizDispersa *salaCine;

    void inordenTablaCliente(NodoBST* nodo, int& fila);
    void dibujarMatrizCliente();
    NodoBST* buscarPeliculaRecursivo(NodoBST* nodo, string codigo);
};

#endif // PANELCLIENTE_H