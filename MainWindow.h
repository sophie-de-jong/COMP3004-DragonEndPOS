#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class CafeMenu;
class LoginControl;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    LoginControl* loginControl;
    CafeMenu* cafe;

private slots:
    void on_loginButton_clicked();
    void enter_pressed();
};
#endif // MAINWINDOW_H
