#ifndef PANELLOGIN_H
#define PANELLOGIN_H

#include <QWidget>

namespace Ui {
class PanelLogin;
}

class PanelLogin : public QWidget
{
    Q_OBJECT

public:
    explicit PanelLogin(QWidget *parent = nullptr);
    ~PanelLogin();

private:
    Ui::PanelLogin *ui;
};

#endif // PANELLOGIN_H
