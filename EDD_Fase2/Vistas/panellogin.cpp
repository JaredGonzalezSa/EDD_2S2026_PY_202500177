#include "panellogin.h"
#include "ui_panellogin.h"
#include "Modelos/gestorjson.h"
#include <QMessageBox>
#include <QInputDialog>

PanelLogin::PanelLogin(QWidget *parent) : QWidget(parent), ui(new Ui::PanelLogin) {
    ui->setupUi(this);
    arbolClientes = nullptr; 
}

PanelLogin::~PanelLogin() {
    delete ui;
}

void PanelLogin::setEstructurasClientes(ArbolB* arbol, TablaHash* hash) {
    this->arbolClientes = arbol;
    this->tablaReservas = hash;
}

void PanelLogin::on_btnLogin_clicked() {
    QString user = ui->txtUsuario->text();
    QString pass = ui->txtPassword->text();

    // Credenciales del Administrador (Según PDF)
    if(user == "AdminCine@gmail.com" && pass == "admin123Pass") {
        emit loginExitoso(1, "ADMIN");
        return;
    }

    if (arbolClientes == nullptr) return;

    // Credenciales del Cliente
    Cliente* c = arbolClientes->buscarPorCorreo(user.toStdString());
    if (c != nullptr && c->password == pass.toStdString()) {
        emit loginExitoso(2, QString::fromStdString(c->id)); // Pasamos su ID a la interfaz principal
    } else {
        QMessageBox::warning(this, "Error de Autenticación", "Correo o contraseña incorrectos.");
    }
}
void PanelLogin::on_btnRegistrarse_clicked() {
    if (arbolClientes == nullptr) return;

    QString correo = QInputDialog::getText(this, "Registro", "Ingrese su Correo:");
    if (correo.isEmpty()) return;

    if (arbolClientes->buscarPorCorreo(correo.toStdString()) != nullptr) {
        QMessageBox::critical(this, "Error", "El correo ya está registrado.");
        return;
    }

    QString nombre = QInputDialog::getText(this, "Registro", "Nombre Completo:");
    QString tel = QInputDialog::getText(this, "Registro", "Teléfono:");
    QString pass = QInputDialog::getText(this, "Registro", "Contraseña:", QLineEdit::Password);

    // ---> MAGIA: AUTO-CALCULAMOS EL ID <---
    string nuevoId = arbolClientes->obtenerSiguienteID();

    Cliente nuevoCliente(nuevoId, nombre.toStdString(), correo.toStdString(), tel.toStdString(), pass.toStdString(), "cliente");
    arbolClientes->insertar(nuevoCliente);

    // PERSISTENCIA
    QString ruta = QCoreApplication::applicationDirPath() + "/clientes.json";
    GestorJSON::persistirClientesYReservas(ruta, arbolClientes, tablaReservas);

    QMessageBox::information(this, "Éxito", "Registro completado.\nSu ID asignado es: " + QString::fromStdString(nuevoId) + "\nYa puede iniciar sesión.");
}