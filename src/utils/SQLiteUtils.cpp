//
// Created by XPQ on 2025/10/31.
//

#include "include/utils/SQLiteUtils.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDir>
#include <QFile>

const QString CONNECTION_NAME = "fishing_log_connection";

bool SQLiteUtils::connectToDatabase() {
    if (QSqlDatabase::contains(CONNECTION_NAME)) {
        QSqlDatabase existing_db = QSqlDatabase::database(CONNECTION_NAME);
        if (existing_db.isOpen()) {
            return true;
        }
    }

    QString dbPath = QDir::currentPath() + "/resource/databases/fishing_log.db";

    if (!QFile::exists(dbPath)) {
        qDebug() << "Error: Database file not found at" << dbPath;
        return false;
    }

    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE", CONNECTION_NAME);
    db.setDatabaseName(dbPath);

    if (!db.open()) {
        qDebug() << "Error: Failed to open database:" << db.lastError().text();
        return false;
    }

    QSqlQuery createQuery(db);
    if (!createQuery.exec("CREATE TABLE IF NOT EXISTS fish ("
                          "id INTEGER PRIMARY KEY AUTOINCREMENT, "
                          "fish_name TEXT NOT NULL, "
                          "quality TEXT, "
                          "weight REAL, "
                          "rod TEXT, "
                          "bait TEXT, "
                          "record_date TEXT"
                          ");")) {qDebug() << "Error creating table:" << createQuery.lastError().text();}

    qDebug() << "Database connected successfully.";
    return true;
}

void SQLiteUtils::closeDatabase() {
    if (QSqlDatabase::contains(CONNECTION_NAME)) {
        QSqlDatabase::database(CONNECTION_NAME).close();
        QSqlDatabase::removeDatabase(CONNECTION_NAME);
        qDebug() << "Database connection closed.";
    }
}