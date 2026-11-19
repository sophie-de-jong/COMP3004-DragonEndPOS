#include "CustomerAccount.h"

CustomerAccount::CustomerAccount(const QString& name,
                                 const QString& username,
                                 const QString& email,
                                 const QString& homeAddress,
                                 int loyaltyPointsNumber,
                                 int loyaltyPointsBalance,
                                 double accountCreditBalance)
    : Account(name, username),
      email(email),
      homeAddress(homeAddress),
      loyaltyPointsNumber(loyaltyPointsNumber),
      loyaltyPointsBalance(loyaltyPointsBalance),
      accountCreditBalance(accountCreditBalance),
      currentOrder(nullptr)
{
}

const QString& CustomerAccount::getEmail() const
{
    return email;
}

const QString& CustomerAccount::getHomeAddress() const
{
    return homeAddress;
}

int CustomerAccount::getLoyaltyPointsNumber() const
{
    return loyaltyPointsNumber;
}

int CustomerAccount::getLoyaltyPointsBalance() const
{
    return loyaltyPointsBalance;
}

double CustomerAccount::getAccountCreditBalance() const
{
    return accountCreditBalance;
}

double CustomerAccount::getAccountCreditFloorBalance() const
{
    return qFloor(accountCreditBalance * 100 + 1e-9)/100.0;
}

void CustomerAccount::setEmail(const QString& email)
{
    this->email = email;
}

void CustomerAccount::setHomeAddress(const QString& homeAddress)
{
    this->homeAddress = homeAddress;
}

void CustomerAccount::addLoyaltyPoints(int points)
{
    if (points > 0)
        loyaltyPointsBalance += points;
}

void CustomerAccount::deductLoyaltyPoints(int points)
{
    loyaltyPointsBalance -= points;
    if (loyaltyPointsBalance < 0)
        loyaltyPointsBalance = 0;
}

void CustomerAccount::addAccountCredit(double amount)
{
    if (amount > 0.0)
        accountCreditBalance += amount;
}

void CustomerAccount::deductAccountCredit(double amount)
{
    accountCreditBalance -= amount;
    if (accountCreditBalance < 0.0)
        accountCreditBalance = 0.0;
}

Order* CustomerAccount::getCurrentOrder() const
{
    return currentOrder;
}

void CustomerAccount::setCurrentOrder(Order* order)
{
    currentOrder = order;
}

void CustomerAccount::removeCurrentOrder(){
    currentOrder = nullptr;
}

const QVector<Order*>& CustomerAccount::getOrderHistory() const
{
    return orderHistory;
}

void CustomerAccount::addOrderToHistory(Order* order)
{
    if (order)
        orderHistory.append(order);
}
