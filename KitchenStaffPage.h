#ifndef KITCHENSTAFFPAGE_H
#define KITCHENSTAFFPAGE_H

#include <Page.h>
#include <KitchenStaffAccount.h>

QT_BEGIN_NAMESPACE
namespace Ui { class KitchenStaffPage; }
QT_END_NAMESPACE

class KitchenStaffPage : public Page
{
    Q_OBJECT

public:
    KitchenStaffPage(KitchenStaffAccount* account, QWidget *parent = nullptr);
    ~KitchenStaffPage();

private:
    Ui::KitchenStaffPage *kitchenStaffUi;
};

#endif // KITCHENSTAFFPAGE_H
