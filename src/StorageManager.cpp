#include "StorageManager.h"

#include <QCoreApplication>
#include <QSqlError>
#include <QDebug>

StorageManager::StorageManager()
    : accounts(), menuItems(), orders()
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    QString dbPath = QCoreApplication::applicationDirPath() + "/dragonEndPOS.sqlite3";

    db.setDatabaseName(dbPath);

    if (!db.open())
    {
        qDebug() << "DB Error:" << db.lastError().text();
        return;
    }
    qDebug() << "Database connected successfully";
}
