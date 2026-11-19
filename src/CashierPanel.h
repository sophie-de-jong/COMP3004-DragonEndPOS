#ifndef CASHIERPANEL_H
#define CASHIERPANEL_H

#include <Panel.h>
#include <CashierAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class CashierPanel; }
QT_END_NAMESPACE

class CashierPanel : public Panel
{
    Q_OBJECT

public:
    CashierPanel(CashierAccount* account, QWidget *parent = nullptr);
    ~CashierPanel();

private:
    Ui::CashierPanel *cashierUi;
};

#endif // CASHIERPANEL_H
