#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QLineEdit> // NUEVO: La librería que le falta al compilador

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // 1. Inicializar el enrutador y definirlo como el centro de la ventana
    enrutador = new QStackedWidget(this);
    setCentralWidget(enrutador);


    // 2. Instanciar las vistas
    vistaLogin = new PanelLogin();
    vistaAdmin = new PanelAdmin();
    vistaCliente = new PanelCliente();

    // 3. Agregar las vistas al enrutador (El orden importa)
    enrutador->addWidget(vistaLogin);   // Índice 0
    enrutador->addWidget(vistaAdmin);   // Índice 1
    enrutador->addWidget(vistaCliente); // Índice 2

    // 4. Conectar la señal del login con nuestra función de cambio de vista
    connect(vistaLogin, &PanelLogin::loginExitoso, this, &MainWindow::cambiarVista);
    // NUEVOS CONECTORES PARA EL LOGOUT
    connect(vistaAdmin, &PanelAdmin::salirAlLogin, this, &MainWindow::cerrarSesion);
    connect(vistaCliente, &PanelCliente::salirAlLogin, this, &MainWindow::cerrarSesion);



    // 5. Configuraciones iniciales de la ventana
    enrutador->setCurrentIndex(0); // Mostrar siempre el login al iniciar
    setFixedSize(1220, 715);; // Tamaño generoso y profesional
    setWindowTitle("CinemaUsac - Sistema de Gestion Institucional");
}

MainWindow::~MainWindow() {
    delete ui;
}

// Controlador de navegación
void MainWindow::cambiarVista(int rol) {
    if(rol == 1) {
        vistaAdmin->refrescarInterfaz();
        enrutador->setCurrentIndex(1); // Muestra el PanelAdmin
    } else if (rol == 2) {
        // Antes de mostrar el Panel Cliente, le pasamos los datos del Admin
        vistaCliente->setEstructuras(
            vistaAdmin->arbolCartelera,
            vistaAdmin->listaPromos,
            vistaAdmin->listaSolicitudes,
            vistaAdmin->salaCine
            );
        vistaCliente->refrescarInterfaz(); // Obligamos a que pinte las tablas

        enrutador->setCurrentIndex(2); // Muestra el PanelCliente
    }
}


// NUEVA FUNCIÓN AL FINAL DEL ARCHIVO
void MainWindow::cerrarSesion() {
    // Limpiamos los campos del login por seguridad visual
    vistaLogin->findChild<QLineEdit*>("txtUsuario")->clear();
    vistaLogin->findChild<QLineEdit*>("txtPassword")->clear();

    enrutador->setCurrentIndex(0); // Volvemos al índice 0 (PanelLogin)
}