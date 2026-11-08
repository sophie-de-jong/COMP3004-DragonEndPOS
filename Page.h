#ifndef PAGE_H
#define PAGE_H

#include <QWidget>
#include <Account.h>

QT_BEGIN_NAMESPACE
namespace Ui { class Page; }
QT_END_NAMESPACE

class Page : public QWidget
{
    Q_OBJECT

public:
    Page(Account* account, QWidget *parent = nullptr);
    ~Page();

signals:
    void logoutRequested();

protected:
    Ui::Page *ui;
};

#endif // PAGE_H
