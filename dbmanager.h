#ifndef DBMANAGER_H
#define DBMANAGER_H
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QString>
#include <QMutex>
#include <QDebug>
#include <QObject>

class DBManager : public QObject
{
    Q_OBJECT
public:
    explicit DBManager(QObject *parent = nullptr);
    ~DBManager();

    static DBManager& instance();
    DBManager(const DBManager&)=delete;
    DBManager& operateor(const DBManager&)=delete;

    //获取数据库连接
    QSqlDatabase getDB();

    //初始化数据库
    void initDatabase();

    //建立employee表
    void createEmployeeTable();

    void closeDB();

private:
    QSqlDatabase db;

    bool isOpen=false;

    QMutex mutex;

signals:

};

#endif // DBMANAGER_H
