#include "dbmanager.h"

DBManager::DBManager(QObject *parent) : QObject(parent)
{
    initDatabase();
}

DBManager& DBManager::instance(){
    static DBManager instance;
    return instance;
}

DBManager::~DBManager(){
    closeDB();
}

QSqlDatabase DBManager::getDB(){
    return db;
}

//初始化数据库
void DBManager::initDatabase(){
    if(isOpen){
        return;
    }

    db=QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName("AttendanceSystem.db");

    if(!db.open()){
        qCritical()<<"数据库打开失败："<<db.lastError().text();
        return;
    }

    isOpen=true;
    qDebug()<<"数据库打开成功";
    //建表
    createEmployeeTable();
}

//建立employee表
void DBManager::createEmployeeTable(){
    QSqlQuery query(db);
    QString sql=R"(
            CREATE TABLE IF NOT EXISTS employee(
            id INTEGER PRIMARY KEY AUTOINCREMENT,
            em_id TEXT NOT NULL,
            em_department TEXT NOT NULL,
            time TEXT
                )
                )";

    bool ok=query.exec(sql);
    if(!ok){
        qDebug()<<"建表失败："<<query.lastError().text();
        return;
    }

    qDebug()<<"建表成功";
}

void DBManager::closeDB(){
    QMutexLocker locker(&mutex);
    if(isOpen && db.isOpen()){
        db.close();
        isOpen=false;
        qDebug()<<"数据库关闭";
    }
}
