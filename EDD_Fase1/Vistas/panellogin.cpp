#include "panellogin.h"
#include "ui_panellogin.h"

PanelLogin::PanelLogin(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::PanelLogin)
{
    ui->setupUi(this);
}

PanelLogin::~PanelLogin()
{
    delete ui;
}
