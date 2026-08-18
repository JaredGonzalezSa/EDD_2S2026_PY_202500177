#include "panellogin.h"
#include "ui_panellogin.h"
#include <QMessageBox>

PanelLogin::PanelLogin(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::PanelLogin)
{
    ui->setupUi(this);
}

PanelLogin::~PanelLogin() {
    delete ui;
}

// Lógica de validación
void PanelLogin::on_btnLogin_clicked() {
    QString user = ui->txtUsuario->text();
    QString pass = ui->txtPassword->text();

    // Credenciales quemadas iniciales para probar el enrutamiento
    if(user == "admin" && pass == "admin") {
        emit loginExitoso(1);
    } else if (user == "cliente" && pass == "cliente") {
        emit loginExitoso(2);
    } else {
        QMessageBox::warning(this, "Error de Autenticacion", "Credenciales incorrectas. Intente nuevamente.");
    }
}