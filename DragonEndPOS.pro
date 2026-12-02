QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

INCLUDEPATH += src

SOURCES += \
    src/Account.cpp \
    src/AccountRepository.cpp \
    src/AdminAccount.cpp \
    src/AdminPanel.cpp \
    src/CancelOnlineOrderControl.cpp \
    src/CashierAccount.cpp \
    src/CashierPanel.cpp \
    src/CustomerAccount.cpp \
    src/CustomerPanel.cpp \
    src/Ingredient.cpp \
    src/KitchenStaffAccount.cpp \
    src/KitchenStaffPanel.cpp \
    src/LoginControl.cpp \
    src/MainControl.cpp \
    src/MainWindow.cpp \
    src/ManagerAccount.cpp \
    src/ManagerPanel.cpp \
    src/MenuItem.cpp \
    src/MenuItemRepository.cpp \
    src/Order.cpp \
    src/OrderItem.cpp \
    src/OrderQueue.cpp \
    src/OrderRepository.cpp \
    src/Panel.cpp \
    src/PlaceOnlineOrderControl.cpp \
    src/StorageManager.cpp \
    src/ViewCafeMenuControl.cpp \
    src/ViewCustomerOnlineDashboardControl.cpp \
    src/ViewOrderPickupControl.cpp \
    src/ViewOrderQueueControl.cpp \
    src/main.cpp

HEADERS += \
    src/Account.h \
    src/AccountRepository.h \
    src/AdminAccount.h \
    src/AdminPanel.h \
    src/CancelOnlineOrderControl.h \
    src/CashierAccount.h \
    src/CashierPanel.h \
    src/CustomerAccount.h \
    src/CustomerPanel.h \
    src/Ingredient.h \
    src/KitchenStaffAccount.h \
    src/KitchenStaffPanel.h \
    src/LoginControl.h \
    src/MainControl.h \
    src/MainWindow.h \
    src/ManagerAccount.h \
    src/ManagerPanel.h \
    src/MenuItem.h \
    src/MenuItemRepository.h \
    src/Order.h \
    src/OrderItem.h \
    src/OrderQueue.h \
    src/OrderRepository.h \
    src/Panel.h \
    src/PlaceOnlineOrderControl.h \
    src/StorageManager.h \
    src/ViewCafeMenuControl.h \
    src/ViewCustomerOnlineDashboardControl.h \
    src/ViewOrderPickupControl.h \
    src/ViewOrderQueueControl.h

FORMS += \
    ui/AdminPanel.ui \
    ui/CashierPanel.ui \
    ui/CustomerPanel.ui \
    ui/KitchenStaffPanel.ui \
    ui/MainWindow.ui \
    ui/ManagerPanel.ui \
    ui/Panel.ui

# Copy db to build directory on first build
copydb.commands = test -f $$OUT_PWD/dragonEndPOS.sqlite3 || cp $$PWD/dragonEndPOS.sqlite3 $$OUT_PWD/

QMAKE_EXTRA_TARGETS += copydb
PRE_TARGETDEPS += copydb

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
