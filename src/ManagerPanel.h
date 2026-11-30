#ifndef MANAGERPANEL_H
#define MANAGERPANEL_H

#include <Panel.h>
#include <ManagerAccount.h>

#include "ManagerAccount.h"
#include "ViewCafeMenuControl.h"

QT_BEGIN_NAMESPACE
namespace Ui { class ManagerPanel; }
QT_END_NAMESPACE

class ManagerPanel : public Panel
{
    Q_OBJECT

public:
    ManagerPanel(ManagerAccount* account, StorageManager* storage, QWidget *parent = nullptr);
    ~ManagerPanel();

private:
    void populateMenu();
    void populateItem();
    void setNewPrice();

    Ui::ManagerPanel *managerUi;

    ViewCafeMenuControl* menuControl;
};

#endif // MANAGERPANEL_H
