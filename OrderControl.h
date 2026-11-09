#ifndef ORDERCONTROL_H
#define ORDERCONTROL_H

#include <QString>
#include <QVector>
#include <QPair>

class CafeMenu;                 // was: class Cafe;
class CustomerAccount;
class MenuItem;

class OrderControl
{
public:
    explicit OrderControl(CafeMenu* cafe);          // was: Cafe*

    // Returns an empty string on success, otherwise a user-facing error message.
    QString placeOrder(CustomerAccount* customer,
                       const QVector<QPair<MenuItem*, int>>& items,
                       int pointsUsed,
                       double creditUsed);

private:
    CafeMenu* cafe;                                 // was: Cafe*
};

#endif // ORDERCONTROL_H
