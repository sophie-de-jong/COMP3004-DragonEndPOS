#include "ManagerPanel.h"
#include "ui_ManagerPanel.h"

#include "MenuItem.h"
#include "ViewCafeMenuControl.h"

#include <QMessageBox>
#include <QDebug>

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

    for (int i = 0; i < items.size(); ++i) {
        MenuItem* item = items[i];

        const QString text = QString("[%1] %2")
                                 .arg(item->getCategoryText())
                                 .arg(item->getName());

        managerUi->menuComboBox->addItem(text, i);
    }

    populateItem();
}

void ManagerPanel::populateItem()
{
    managerUi->ingredientsList->clear();

    int index = managerUi->menuComboBox->currentData().toInt();
    MenuItem* item = menuControl->getMenuItems()[index];

    managerUi->nameLabel->setText(QString("Name: %1").arg(item->getName()));
    managerUi->categoryLabel->setText(QString("Category: %1").arg(item->getCategoryText()));
    managerUi->priceLabel->setText(QString("Price: $%1").arg(item->getPrice(), 0,  'f', 2));

    for (const auto& ingredient : item->getRecipe()) {
        const QString text = QString("%1 x %2")
                                 .arg(ingredient.getQuantity())
                                 .arg(ingredient.getName());
        managerUi->ingredientsList->addItem(text);
    }
    managerUi->newPriceSpinBox->setValue(item->getPrice());
}

void ManagerPanel::setNewPrice()
{
    double proposedPrice = managerUi->newPriceSpinBox->value();

    if (proposedPrice <= 0.00) {
        QMessageBox::information(this, "Invalid Price", "Set a price that is greater then $0.00.");
        return;
    }

    int index = managerUi->menuComboBox->currentData().toInt();
    MenuItem* item = menuControl->getMenuItems()[index];

    if (proposedPrice == item->getPrice()) {
        QMessageBox::information(this, "Invalid Price", "Set a price that is different from the previous price.");
        return;
    }

    item->setPrice(proposedPrice);
    menuControl->saveMenuItem(item);

    populateItem();
    QMessageBox::information(
                this, "Price Updated",
                QString("The price of the %1 was updated to $%2")
                    .arg(item->getName())
                    .arg(item->getPrice(), 0, 'f', 2));
}
