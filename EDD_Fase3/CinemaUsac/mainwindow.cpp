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
    // Inyectamos el Árbol B al Login para que pueda consultar las contraseñas
    vistaLogin->setEstructurasClientes(vistaAdmin->arbolClientes, vistaAdmin->tablaReservas);

    // 4. Conectar la señal del login con nuestra función de cambio de vista
    connect(vistaLogin, &PanelLogin::loginExitoso, this, &MainWindow::cambiarVista);
    // NUEVOS CONECTORES PARA EL LOGOUT
    connect(vistaAdmin, &PanelAdmin::salirAlLogin, this, &MainWindow::cerrarSesion);
    connect(vistaCliente, &PanelCliente::salirAlLogin, this, &MainWindow::cerrarSesion);



    // 5. Configuraciones iniciales de la ventana
    enrutador->setCurrentIndex(0); // Mostrar siempre el login al iniciar
    setFixedSize(1220, 780);; // Tamaño generoso y profesional
    setWindowTitle("CinemaUsac - Sistema de Gestion Institucional");
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::cambiarVista(int rol, QString idCliente) {
    if(rol == 1) {
        vistaAdmin->refrescarInterfaz();
        enrutador->setCurrentIndex(1);
    } else if (rol == 2) {
        // Pasamos todas las estructuras maestras desde el Admin al Cliente
        vistaCliente->setEstructuras(
            vistaAdmin->arbolCartelera,
            vistaAdmin->arbolFunciones,
            vistaAdmin->arbolClientes,
            vistaAdmin->tablaReservas,
            vistaAdmin->salaCine,
            vistaAdmin->listaPromos,       // Fase 1
            vistaAdmin->listaSolicitudes,  // Fase 1
            vistaAdmin->grafoSedes,        // Fase 3
            vistaAdmin->blockchain         // Fase 3
            );
        vistaCliente->setClienteLogueado(idCliente); // Le decimos quién entró
        vistaCliente->refrescarInterfaz();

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

void MainWindow::closeEvent(QCloseEvent *event) {
    if (vistaAdmin != nullptr) {
        vistaAdmin->guardarPersistenciaLZW();
    }
    QMainWindow::closeEvent(event);
}