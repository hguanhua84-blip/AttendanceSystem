#include "employeedao.h"

EmployeeDao::EmployeeDao(QObject *parent) : QObject(parent)
{

}

bool EmployeeDao::insertEmp(const EmployeeEntity& emp){
    QSqlQuery query(DBManager::instance().getDB());

    QString sql=R"(
            INSERT INTO employee(em_id,em_department,time)
            VALUES(:em_id,:em_department,:time)
                )";

    query.prepare(sql);
    query.bindValue(":em_id",emp.em_id);
    query.bindValue(":em_department",emp.em_department);
    query.bindValue(":time",emp.time);

    qDebug()<<"dao层插入数据"<<emp.em_id<<" "<<emp.em_department<<" "<<emp.time;

    if(!query.exec()){
        qDebug()<<"插入员工考勤信息错误："<<query.lastError().text();
        return false;
    }
    qDebug()<<"插入员工考勤信息正常";
    return true;
}
