#ifndef ADMINPAGE_H
#define ADMINPAGE_H

#include <Page.h>
#include <AdminAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class AdminPage; }
QT_END_NAMESPACE

class AdminPage : public Page
{
    Q_OBJECT

public:
    AdminPage(AdminAccount* account, QWidget *parent = nullptr);
    ~AdminPage();

private:
    Ui::AdminPage *adminUi;
};

#endif // ADMINPAGE_H
