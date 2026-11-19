#ifndef ADMINPANEL_H
#define ADMINPANEL_H

#include <Panel.h>
#include <AdminAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class AdminPanel; }
QT_END_NAMESPACE

class AdminPanel : public Panel
{
    Q_OBJECT

public:
    AdminPanel(AdminAccount* account, QWidget *parent = nullptr);
    ~AdminPanel();

private:
    Ui::AdminPanel *adminUi;
};

#endif // ADMINPANEL_H
