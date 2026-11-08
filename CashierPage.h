#ifndef CASHIERPAGE_H
#define CASHIERPAGE_H

#include <Page.h>
#include <CashierAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class CashierPage; }
QT_END_NAMESPACE

class CashierPage : public Page
{
    Q_OBJECT

public:
    CashierPage(CashierAccount* account, QWidget *parent = nullptr);
    ~CashierPage();

private:
    Ui::CashierPage *cashierUi;
};

#endif // CASHIERPAGE_H
