#ifndef PANELCLIENTE_H
#define PANELCLIENTE_H

#include <QWidget>

namespace Ui {
class PanelCliente;
}

class PanelCliente : public QWidget
{
    Q_OBJECT

public:
    explicit PanelCliente(QWidget *parent = nullptr);
    ~PanelCliente();

private:
    Ui::PanelCliente *ui;
};

#endif // PANELCLIENTE_H
