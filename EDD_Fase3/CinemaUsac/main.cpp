#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    // Inyección de Estilo Global (CSS para Qt)
    a.setStyleSheet(
        "QMainWindow, QWidget { background-color: #141414; color: #FFFFFF; font-family: 'Segoe UI', Arial; }"
        "QLineEdit { background-color: #2b2b2b; border: 1px solid #404040; border-radius: 4px; padding: 10px; font-size: 14px; }"
        "QLineEdit:focus { border: 1px solid #E50914; }" // Acento en rojo cine
        "QPushButton { background-color: #E50914; color: white; font-weight: normal; font-size: 12px; border-radius: 4px; padding: 10px; }"
        "QPushButton:hover { background-color: #f40612; }"
        "QTableWidget { background-color: #1b1b1b; alternate-background-color: #222222; gridline-color: #333333; border: 1px solid #333; border-radius: 4px; }"
        "QHeaderView::section { background-color: #2a2a2a; color: white; padding: 6px; border: 1px solid #333; font-weight: bold; }"
        );

    MainWindow w;
    w.show();
    return a.exec();
}