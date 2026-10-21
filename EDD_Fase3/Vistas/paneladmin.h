#ifndef PANELADMIN_H
#define PANELADMIN_H

#include <QWidget>
#include <QTableWidgetItem>
#include <QListWidgetItem>
#include "Estructuras/arbolbst.h"
#include "Estructuras/listapromociones.h"
#include "Estructuras/listasolicitudes.h"
#include "Estructuras/matrizdispersa.h"
// ---> NUEVAS LIBRERÍAS DE LA FASE 2 <---
#include "Estructuras/arbolavl.h"
#include "Estructuras/arbolb.h"
#include "Estructuras/tablahash.h"
#include "Modelos/gestorjson.h"
#include "Estructuras/blockchain.h"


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
    // ---> ESTRUCTURAS FASE 2 <---
    ArbolAVL *arbolFunciones;
    ArbolB *arbolClientes;
    TablaHash *tablaReservas;
    // ---> ESTRUCTURAS FASE 3 <---
    GrafoSedes *grafoSedes;
    Blockchain *blockchain;
signals:
    void salirAlLogin(); // NUEVO: La señal que emitiremos

private slots:
    void on_btnCargaMasiva_clicked();
    void on_btnCargaMasivaClientes_clicked(); // ---> NUEVO BOTÓN



    void on_btnAgregarPromo_clicked();
    void on_btnAgregarBeneficio_clicked();
    void on_listaVisualPromos_itemClicked(QListWidgetItem *item);


    void on_btnAceptarSolicitud_clicked();
    void on_btnRechazarSolicitud_clicked();
    //void on_btnCrearSala_clicked();
    void on_btnAgregarPelicula_clicked();
    void on_btnEliminarPelicula_clicked();
    void on_btnLiberarAsiento_clicked();
    void on_btnCerrarSesion_clicked();

    void on_btnReporteCartelera_clicked();
    void on_btnReporteSolicitudes_clicked();
    void on_btnReportePromociones_clicked();
    void on_btnReporteMatriz_clicked();
    void on_btnReporteFunciones_clicked();
    void on_btnReporteClientes_clicked();
    void on_btnReporteReservas_clicked();
    void on_btnListarClientes_clicked();
    void on_btnVerReservasCliente_clicked();

    void on_btnAgregarFuncion_clicked();
    void on_btnEditarFuncion_clicked();
    void on_btnEliminarFuncion_clicked(); // Sustituirá al viejo que solo vaciaba la matriz

    void on_btnCargarMatrizFuncion_clicked(); // <-- NUEVO
    
    // Reportes Fase 3
    void on_btnReporteGrafoSedes_clicked();
    void on_btnReporteListaAdyacencia_clicked();
    
    // Funcionalidades Grafo Fase 3
    void on_btnGestionSedes_clicked();
    void on_btnPeliculasPorSede_clicked();
    void on_btnCaminoBFS_clicked();
    void on_btnRankingSedes_clicked();

    // Blockchain Fase 3
    void on_btnGenerarBloque_clicked();
    void on_btnVentasTotales_clicked();
    void on_btnReporteBlockchain_clicked();
    void on_btnReporteMerkle_clicked();
    
    // Persistencia LZW (.edd) Fase 3
    void on_btnPersistirLZW_clicked();
    void on_btnCargarLZW_clicked();
    
    // Mejoras de UX Admin
    void on_tablaCartelera_cellClicked(int row, int column);
    void on_btnBuscarPelicula_clicked();

public:
    bool guardarPersistenciaLZW();
    bool cargarPersistenciaLZW();

private:
    Ui::PanelAdmin *ui;

    void actualizarTabla();
    void inordenTabla(NodoBST* nodo, int& fila);
    void actualizarListaPromos();

    // NUEVO Método actualizador
    void actualizarPanelSolicitudes();
    void dibujarMatriz();

    void escribirNodoDOT(NodoBST* nodo, std::ofstream& archivo);
    void escribirNodoAVL_DOT(NodoAVL* nodo, std::ofstream& archivo);
    void escribirNodoB_DOT(NodoB* nodo, std::ofstream& archivo);
    void mostrarVisorImagen(QString rutaImagen); // <<< NUEVA FUNCIÓN

    void inordenClientes(NodoB* nodo, int& fila);
    void preordenClientes(NodoB* nodo, int& fila);
    void postordenClientes(NodoB* nodo, int& fila);

    Funcion funcionActivaEnPantalla; // Para saber a qué archivo JSON quitarle el asiento
};

#endif // PANELADMIN_H