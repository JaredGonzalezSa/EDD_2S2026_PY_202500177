#ifndef PANELLOGIN_H
#define PANELLOGIN_H
#include "Estructuras/arbolb.h"
#include "Estructuras/tablahash.h"
#include <QWidget>

namespace Ui {
class PanelLogin;
}

class PanelLogin : public QWidget {
    Q_OBJECT

public:
    explicit PanelLogin(QWidget *parent = nullptr);
    ~PanelLogin();

    // Declaramos la señal que emitiremos al sistema


    ArbolB* arbolClientes;
    TablaHash* tablaReservas;
    void setEstructurasClientes(ArbolB* arbol, TablaHash* hash);
signals:
    void loginExitoso(int rol, QString idCliente); // MODIFICADO

    // El "slot" que reacciona a nuestro botón
private slots:
    void on_btnLogin_clicked();
    void on_btnRegistrarse_clicked(); // NUEVO

private:
    Ui::PanelLogin *ui;
};

#endif // PANELLOGIN_H