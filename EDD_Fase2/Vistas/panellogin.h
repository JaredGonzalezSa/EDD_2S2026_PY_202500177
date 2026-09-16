#ifndef PANELLOGIN_H
#define PANELLOGIN_H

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
signals:
    void loginExitoso(int rol); // 1 = Admin, 2 = Cliente

    // El "slot" que reacciona a nuestro botón
private slots:
    void on_btnLogin_clicked();

private:
    Ui::PanelLogin *ui;
};

#endif // PANELLOGIN_H