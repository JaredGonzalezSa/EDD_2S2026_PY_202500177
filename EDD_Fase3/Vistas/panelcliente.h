#ifndef PANELCLIENTE_H
#define PANELCLIENTE_H

#include <QWidget>
#include <QTableWidgetItem>
#include <QListWidgetItem>

// ESTRUCTURAS FASE 1 Y FASE 2
#include "Estructuras/arbolbst.h"
#include "Estructuras/matrizdispersa.h"
#include "Estructuras/listapromociones.h" // RESTAURADO
#include "Estructuras/listasolicitudes.h" // RESTAURADO
#include "Estructuras/arbolavl.h"
#include "Estructuras/arbolb.h"
#include "Estructuras/tablahash.h"
#include "Estructuras/grafosedes.h"
#include "Estructuras/blockchain.h"
#include "Modelos/gestorjson.h"

namespace Ui { class PanelCliente; }

class PanelCliente : public QWidget {
    Q_OBJECT

public:
    explicit PanelCliente(QWidget *parent = nullptr);
    ~PanelCliente();

    // Recibe las estructuras de memoria
    void setEstructuras(ArbolBST* bst, ArbolAVL* avl, ArbolB* b, TablaHash* hash, MatrizDispersa* sala, ListaPromociones* promos, ListaSolicitudes* sol, GrafoSedes* grafo = nullptr, Blockchain* bc = nullptr);
    void setClienteLogueado(QString id);
    void refrescarInterfaz();

signals:
    void salirAlLogin();

private slots:
    // Botones Fase 1 y 2
    void on_btnBuscarPelicula_clicked();
    void on_btnReservarAsiento_clicked();
    void on_btnCancelarReserva_clicked();
    void on_btnCerrarSesion_clicked();
    
    // UI Mejorada
    void on_tablaCarteleraCliente_cellClicked(int row, int column);
    void on_txtBuscarPelicula_textChanged(const QString &arg1);

    // Restaurados Fase 1
    void on_listaPromosCliente_itemClicked(QListWidgetItem *item);
    void on_btnCrearSolicitud_clicked();
    void on_btnConsultarSolicitud_clicked();

    // Nuevos Fase 2 y 3
    void on_btnVerHistorial_clicked();
    void on_btnEditarPerfil_clicked();
    void on_btnSedesSimilares_clicked();
    void on_btnComprobante_clicked();

private:
    Ui::PanelCliente *ui;

    ArbolBST *arbolCartelera;
    MatrizDispersa *salaCine;
    ListaPromociones *listaPromos;       // RESTAURADO
    ListaSolicitudes *listaSolicitudes;  // RESTAURADO
    ArbolAVL *arbolFunciones;
    ArbolB *arbolClientes;
    TablaHash *tablaReservas;
    GrafoSedes *grafoSedes;
    Blockchain *blockchain;

    QString idClienteLogueado;
    Funcion funcionActiva;

    void inordenTablaCliente(NodoBST* nodo, int& fila);
    void dibujarMatrizCliente();
    NodoBST* buscarPeliculaRecursivo(NodoBST* nodo, string codigo);
};

#endif // PANELCLIENTE_H