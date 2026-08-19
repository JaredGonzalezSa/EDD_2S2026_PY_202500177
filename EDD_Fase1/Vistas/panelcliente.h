#ifndef PANELCLIENTE_H
#define PANELCLIENTE_H

#include <QWidget>
#include <QTableWidgetItem>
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

    // Método puente para recibir la base de datos en vivo del Admin
    void setEstructuras(ArbolBST* arbol, ListaPromociones* promos, ListaSolicitudes* sol, MatrizDispersa* sala);
    void refrescarInterfaz(); // Actualiza todo cuando el cliente entra

signals:
    void salirAlLogin(); // NUEVO: La señal que emitiremos

private slots:
    void on_btnBuscarPelicula_clicked();
    void on_btnReservarAsiento_clicked();
    void on_btnCancelarReserva_clicked();
    void on_btnCerrarSesion_clicked(); // NUEVO: El clic del boton

private:
    Ui::PanelCliente *ui;

    // Punteros locales que apuntarán a la memoria compartida
    ArbolBST *arbolCartelera;
    ListaPromociones *listaPromos;
    ListaSolicitudes *listaSolicitudes;
    MatrizDispersa *salaCine;



    // Métodos internos
    void inordenTablaCliente(NodoBST* nodo, int& fila);
    void dibujarMatrizCliente();
    NodoBST* buscarPeliculaRecursivo(NodoBST* nodo, string codigo); // Buscar en BST
};

#endif // PANELCLIENTE_H