#ifndef CUSTOMERACCOUNT_H
#define CUSTOMERACCOUNT_H

#include <Account.h>
#include <QString>
#include <QVector>
#include <QtMath>

class Order;

class CustomerAccount : public Account
{
public:
    CustomerAccount(const QString& name,
                    const QString& username,
                    const QString& email,
                    const QString& homeAddress,
                    int loyaltyPointsNumber,
                    int loyaltyPointsBalance,
                    double accountCreditBalance);

    const QString& getEmail() const;
    const QString& getHomeAddress() const;
    int getLoyaltyPointsNumber() const;
    int getLoyaltyPointsBalance() const;
    double getAccountCreditBalance() const;
    double getAccountCreditFloorBalance() const;

    void setEmail(const QString& email);
    void setHomeAddress(const QString& homeAddress);

    void addLoyaltyPoints(int points);
    void deductLoyaltyPoints(int points);
    void addAccountCredit(double amount);
    void deductAccountCredit(double amount);

    Order* getCurrentOrder() const;
    void setCurrentOrder(Order* order);
    void removeCurrentOrder();

    const QVector<Order*>& getOrderHistory() const;
    void addOrderToHistory(Order* order);

private:
    QString email;
    QString homeAddress;
    int loyaltyPointsNumber;
    int loyaltyPointsBalance;
    double accountCreditBalance;
    Order* currentOrder;
    QVector<Order*> orderHistory;
};

#endif // CUSTOMERACCOUNT_H
