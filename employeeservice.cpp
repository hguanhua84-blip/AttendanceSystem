#include "employeeservice.h"

EmployeeService::EmployeeService(QObject *parent) : QObject(parent)
{
    dao=new EmployeeDao();
}
EmployeeService::~EmployeeService(){
    delete dao;
}

bool EmployeeService::add(const EmployeeEntity& emp){
    if(emp.time.isEmpty()||emp.em_id.isEmpty()||emp.em_department.isEmpty()){
        qDebug()<<"前端传入的emp有空";
        return false;
    }
    qDebug()<<"service层插入数据"<<emp.em_id<<" "<<emp.em_department<<" "<<emp.time;
    bool ok=dao->insertEmp(emp);
    return ok;
}
