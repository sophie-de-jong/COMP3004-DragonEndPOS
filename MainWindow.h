#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "CafeMenu.h"
#include "LoginControl.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    // Inject dependencies
    MainWindow(LoginControl* loginControl, CafeMenu* cafe, QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;

    // Boundary holds references, but does NOT own them (no delete in destructor)
    LoginControl* loginControl;
    CafeMenu* cafe;

private slots:
    void on_loginButton_clicked();
    void enter_pressed();
};

#endif // MAINWINDOW_H
