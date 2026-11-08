#ifndef CUSTOMPAGE_H
#define CUSTOMPAGE_H

#include <Page.h>
#include <CustomerAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class CustomerPage; }
QT_END_NAMESPACE

class CustomerPage : public Page
{
    Q_OBJECT

public:
    CustomerPage(CustomerAccount* account, QWidget *parent = nullptr);
    ~CustomerPage();

private:
    Ui::CustomerPage *customerUi;
};

#endif
