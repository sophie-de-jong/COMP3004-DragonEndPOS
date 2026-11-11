#ifndef MANAGERPANEL_H
#define MANAGERPANEL_H

#include <Panel.h>
#include <ManagerAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class ManagerPanel; }
QT_END_NAMESPACE

class ManagerPanel : public Panel
{
    Q_OBJECT

public:
    ManagerPanel(ManagerAccount* account, QWidget *parent = nullptr);
    ~ManagerPanel();

private:
    Ui::ManagerPanel *managerUi;
};

#endif // MANAGERPANEL_H
