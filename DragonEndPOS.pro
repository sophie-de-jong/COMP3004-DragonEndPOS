QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Account.cpp \
    AdminAccount.cpp \
    AdminPanel.cpp \
    CafeMenu.cpp \
    CashierAccount.cpp \
    CashierPanel.cpp \
    CustomerAccount.cpp \
    CustomerPanel.cpp \
    Ingredient.cpp \
    KitchenStaffAccount.cpp \
    KitchenStaffPanel.cpp \
    LoginControl.cpp \
    MainControl.cpp \
    MainWindow.cpp \
    ManagerAccount.cpp \
    ManagerPanel.cpp \
    MenuItem.cpp \
    Order.cpp \
    OrderQueue.cpp \
    Panel.cpp \
    PlaceOnlineOrderControl.cpp \
    StorageManager.cpp \
    ViewCafeMenuControl.cpp \
    ViewCustomerOnlineDashboardControl.cpp \
    ViewOrderQueueControl.cpp \
    main.cpp

HEADERS += \
    Account.h \
    AdminAccount.h \
    AdminPanel.h \
    CafeMenu.h \
    CashierAccount.h \
    CashierPanel.h \
    CustomerAccount.h \
    CustomerPanel.h \
    Ingredient.h \
    KitchenStaffAccount.h \
    KitchenStaffPanel.h \
    LoginControl.h \
    MainControl.h \
    MainWindow.h \
    ManagerAccount.h \
    ManagerPanel.h \
    MenuItem.h \
    Order.h \
    OrderQueue.h \
    Panel.h \
    PlaceOnlineOrderControl.h \
    StorageManager.h \
    ViewCafeMenuControl.h \
    ViewCustomerOnlineDashboardControl.h \
    ViewOrderQueueControl.h

FORMS += \
    AdminPanel.ui \
    CashierPanel.ui \
    CustomerPanel.ui \
    KitchenStaffPanel.ui \
    MainWindow.ui \
    ManagerPanel.ui \
    Panel.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
