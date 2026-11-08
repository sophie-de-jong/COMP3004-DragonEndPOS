#ifndef MANAGERPAGE_H
#define MANAGERPAGE_H

#include <Page.h>
#include <ManagerAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class ManagerPage; }
QT_END_NAMESPACE

class ManagerPage : public Page
{
    Q_OBJECT

public:
    ManagerPage(ManagerAccount* account, QWidget *parent = nullptr);
    ~ManagerPage();

private:
    Ui::ManagerPage *managerUi;
};

#endif // MANAGERPAGE_H
