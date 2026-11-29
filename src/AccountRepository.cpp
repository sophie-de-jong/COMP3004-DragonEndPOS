
#include "AccountRepository.h"

#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

#include "CustomerAccount.h"
#include "KitchenStaffAccount.h"
#include "CashierAccount.h"
#include "ManagerAccount.h"
#include "AdminAccount.h"

AccountRepository::AccountRepository()
{
}

Account* AccountRepository::get(int account_id)
{
    QSqlQuery query;
    query.prepare("SELECT name, username, role FROM accounts WHERE account_id = :id");
    query.bindValue(":id", account_id);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return nullptr;
    }

    if (!query.next())
        return nullptr;

    QString name = query.value("name").toString();
    QString username = query.value("username").toString();
    QString role = query.value("role").toString();

    return buildAccount(name, username, account_id, role);
}

Account* AccountRepository::getByUsername(const QString& username)
{
    QSqlQuery query;
    query.prepare("SELECT account_id, name, role FROM accounts WHERE username = :username");
    query.bindValue(":username", username);

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        return nullptr;
    }

    if (!query.next())
        return nullptr;

    int id = query.value("account_id").toInt();
    QString name = query.value("name").toString();
    QString role = query.value("role").toString();

    return buildAccount(name, username, id, role);
}

Account* AccountRepository::buildAccount(const QString& name, const QString& username, int id, const QString& role)
{
    if (role == "customer") {
        QSqlQuery query;
        query.prepare("SELECT email, address, loyalty_points, account_credit FROM customers WHERE customer_id = :id");
        query.bindValue(":id", id);

        if (!query.exec()) {
            qDebug() << query.lastError().text();
            return nullptr;
        }

        if (!query.next())
            return nullptr;

        QString email = query.value("email").toString();
        QString address = query.value("address").toString();
        int loyaltyPoints = query.value("loyalty_points").toInt();
        double accountCredit = query.value("account_credit").toDouble();

        return new CustomerAccount(name, username, email, address, id, loyaltyPoints, accountCredit);
    } else if (role == "kitchenstaff") {
        return new KitchenStaffAccount(name, username, id);
    } else if (role == "cashier") {
        return new CashierAccount(name, username, id);
    } else if (role == "manager") {
        return new ManagerAccount(name, username, id);
    } else if (role == "admin") {
        return new AdminAccount(name, username, id);
    }
    return nullptr;
}

bool AccountRepository::save(Account* account)
{
    if (!account)
        return false;

    QSqlDatabase db = QSqlDatabase::database();

    if (!db.transaction())
        return false;

    QSqlQuery query;
    query.prepare("UPDATE accounts SET name = :name, username = :username WHERE account_id = :id");
    query.bindValue(":name", account->getName());
    query.bindValue(":username", account->getUsername());
    query.bindValue(":id", account->getId());

    if (!query.exec()) {
        qDebug() << query.lastError().text();
        db.rollback();
        return false;
    }

    if (query.numRowsAffected() == 0) {
        db.rollback();
        return false;
    }

    CustomerAccount* customer = dynamic_cast<CustomerAccount*>(account);
    if (customer) {
        QSqlQuery customerQuery;

        customerQuery.prepare("UPDATE customers SET email = :email, address = :address, loyalty_points = :loyalty_points, account_credit = :account_credit WHERE customer_id = :id");
        customerQuery.bindValue(":email", customer->getEmail());
        customerQuery.bindValue(":address", customer->getHomeAddress());
        customerQuery.bindValue(":loyalty_points", customer->getLoyaltyPointsBalance());
        customerQuery.bindValue(":account_credit", customer->getAccountCreditBalance());
        customerQuery.bindValue(":id", customer->getId());

        if (!customerQuery.exec()) {
            qDebug() << customerQuery.lastError().text();
            db.rollback();
            return false;
        }

        if (customerQuery.numRowsAffected() == 0) {
            db.rollback();
            return false;
        }
    }

    if (!db.commit()) {
        qDebug() << db.lastError().text();
        db.rollback();
        return false;
    }

    return true;
}
