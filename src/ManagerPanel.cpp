#include "ManagerPanel.h"
#include "ui_ManagerPanel.h"

#include "MenuItem.h"
#include "ViewCafeMenuControl.h"

#include <QMessageBox>

ManagerPanel::ManagerPanel(ManagerAccount* account, StorageManager* storage, QWidget *parent)
    : Panel(account, parent),
      managerUi(new Ui::ManagerPanel),
      menuControl(new ViewCafeMenuControl(storage))
{
    managerUi->setupUi(this);

    connect(managerUi->menuComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, (&ManagerPanel::populateItem));
    connect(managerUi->setNewPriceButton, &QPushButton::clicked,
            this, &ManagerPanel::setNewPrice);

    // Initial population
    populateMenu();
}

ManagerPanel::~ManagerPanel()
{
    delete managerUi;
}

void ManagerPanel::populateMenu()
{
    managerUi->menuComboBox->clear();

    const QVector<MenuItem*>& items = menuControl->getMenuItems();

    if (items.isEmpty()) {
        managerUi->menuComboBox->setEnabled(false);
        QMessageBox::warning(this, "Menu Unavailable", "The cafe menu is empty.");
        return;
    }

    managerUi->menuComboBox->setEnabled(true);


    const QVector<QString> categories = {"Sandwich", "Hot Beverage", "Cold Beverage"};
    for (const auto& category : categories)
        for (int i = 0; i < items.size(); ++i) {
            MenuItem* item = items[i];

            if (item->getCategoryText() == category) {
                managerUi->menuComboBox->addItem(item->getName(), i);
            }
        }

    populateItem();
}

void ManagerPanel::populateItem()
{
    managerUi->ingrediantsQuantitiesList->clear();

    QString itemName =  managerUi->menuComboBox->currentText();
    MenuItem* item = menuControl->getMenuItemByName(itemName);

    QString category;
    switch (item->getCategory()) {
    case MenuItem::Sandwich:     category = "Sandwich";      break;
    case MenuItem::HotBeverage:  category = "Hot Beverage";  break;
    case MenuItem::ColdBeverage: category = "Cold Beverage"; break;
    }

    managerUi->nameValueLabel->setText(QString("%1").arg(category));
    managerUi->categoryValueLabel->setText(QString("%1").arg(item->getName()));
    managerUi->priceValueLabel->setText(QString("$%1").arg(item->getPrice(), 0,  'f', 2));

    for (const auto& ingrediant : item->getRecipe()) {
        const QString text = QString("%1 x %2")
                                 .arg(ingrediant.getQuantity())
                                 .arg(ingrediant.getName());
        managerUi->ingrediantsQuantitiesList->addItem(text);
    }
}

void ManagerPanel::setNewPrice()
{
    double proposedPrice = managerUi->newPriceSpinBox->value();
    managerUi->newPriceSpinBox->setValue(0);

    if (proposedPrice <= 0.00) {
        QMessageBox::information(this, "Invalid Price", "Set a price that is greater then $0.00.");
        return;
    } else {
        QString itemName =  managerUi->menuComboBox->currentText();
        MenuItem* item = menuControl->getMenuItemByName(itemName);

        item->setPrice(proposedPrice);
        menuControl->saveMenuItem(item);

        populateItem();
        QMessageBox::information(
                    this, "Price Updated",
                    QString("The price of the %1 was updated to $%2")
                        .arg(item->getName())
                        .arg(item->getPrice(), 0, 'f', 2));
    }
}
