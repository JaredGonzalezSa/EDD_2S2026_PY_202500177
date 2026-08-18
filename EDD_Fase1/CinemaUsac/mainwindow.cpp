#include "mainwindow.h"
#include "ui_mainwindow.h"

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

    // 5. Configuraciones iniciales de la ventana
    enrutador->setCurrentIndex(0); // Mostrar siempre el login al iniciar
    setFixedSize(850, 530);; // Tamaño generoso y profesional
    setWindowTitle("CinemaUsac - Sistema de Gestion Institucional");
}

MainWindow::~MainWindow() {
    delete ui;
}

// Controlador de navegación
void MainWindow::cambiarVista(int rol) {
    if(rol == 1) {
        enrutador->setCurrentIndex(1); // Muestra el PanelAdmin
    } else if (rol == 2) {
        enrutador->setCurrentIndex(2); // Muestra el PanelCliente
    }
}