#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

// Incluimos nuestras vistas de forma directa
#include "panellogin.h"
#include "paneladmin.h"
#include "panelcliente.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Función que escucha la señal del login
public slots:
    void cambiarVista(int rol, QString idCliente); // AGREGAR EL QString
    void cerrarSesion(); // NUEVO: Función para volver al Login

private:
    Ui::MainWindow *ui;

    // Nuestro enrutador profesional
    QStackedWidget *enrutador;

    // Instancias de nuestras pantallas
    PanelLogin *vistaLogin;
    PanelAdmin *vistaAdmin;
    PanelCliente *vistaCliente;

protected:
    void closeEvent(QCloseEvent *event) override;
};
#endif // MAINWINDOW_H