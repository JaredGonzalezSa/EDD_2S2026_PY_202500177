#include "panelcliente.h"
#include "ui_panelcliente.h"

PanelCliente::PanelCliente(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PanelCliente)
{
    ui->setupUi(this);
}

PanelCliente::~PanelCliente()
{
    delete ui;
}
