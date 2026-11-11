#ifndef PANEL_H
#define PANEL_H

#include <QWidget>
#include <Account.h>

QT_BEGIN_NAMESPACE
namespace Ui { class Panel; }
QT_END_NAMESPACE

class Panel : public QWidget
{
    Q_OBJECT

public:
    Panel(Account* account, QWidget *parent = nullptr);
    ~Panel();

signals:
    void logoutRequested();

protected:
    Ui::Panel *ui;
};

#endif // PANEL_H
