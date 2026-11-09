QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Account.cpp \
    AdminAccount.cpp \
    AdminPage.cpp \
    CafeMenu.cpp \
    CashierAccount.cpp \
    CashierPage.cpp \
    CustomerAccount.cpp \
    CustomerPage.cpp \
    Ingredient.cpp \
    KitchenStaffAccount.cpp \
    KitchenStaffPage.cpp \
    LoginControl.cpp \
    MainWindow.cpp \
    ManagerAccount.cpp \
    ManagerPage.cpp \
    MenuItem.cpp \
    Order.cpp \
    OrderQueue.cpp \
    Page.cpp \
    PlaceOnlineOrderControl.cpp \
    ViewCafeMenuControl.cpp \
    ViewCustomerOnlineDashboardControl.cpp \
    main.cpp

HEADERS += \
    Account.h \
    AdminAccount.h \
    AdminPage.h \
    CafeMenu.h \
    CashierAccount.h \
    CashierPage.h \
    CustomerAccount.h \
    CustomerPage.h \
    Ingredient.h \
    KitchenStaffAccount.h \
    KitchenStaffPage.h \
    LoginControl.h \
    MainWindow.h \
    ManagerAccount.h \
    ManagerPage.h \
    MenuItem.h \
    Order.h \
    OrderQueue.h \
    Page.h \
    PlaceOnlineOrderControl.h \
    ViewCafeMenuControl.h \
    ViewCustomerOnlineDashboardControl.h

FORMS += \
    AdminPage.ui \
    CashierPage.ui \
    CustomerPage.ui \
    KitchenStaffPage.ui \
    MainWindow.ui \
    ManagerPage.ui \
    Page.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
