#ifndef PANELADMIN_H
#define PANELADMIN_H

#include <QWidget>
#include <QTableWidgetItem>
#include "Estructuras/arbolbst.h"

namespace Ui {
class PanelAdmin;
}

class PanelAdmin : public QWidget {
    Q_OBJECT

public:
    explicit PanelAdmin(QWidget *parent = nullptr);
    ~PanelAdmin();

private slots:
    void on_btnCargaMasiva_clicked(); // Evento del boton

private:
    Ui::PanelAdmin *ui;
    ArbolBST *arbolCartelera; // Instancia de nuestro backend

    // Métodos para pintar la tabla
    void actualizarTabla();
    void inordenTabla(NodoBST* nodo, int& fila);
};

#endif // PANELADMIN_H
