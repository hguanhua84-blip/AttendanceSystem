#ifndef EMPLOYEESERVICE_H
#define EMPLOYEESERVICE_H

#include <QObject>
#include<employeeentity.h>
#include<employeedao.h>
class EmployeeService : public QObject
{
    Q_OBJECT
public:
    explicit EmployeeService(QObject *parent = nullptr);
    ~EmployeeService();
    bool add(const EmployeeEntity& emp);

private:
    EmployeeDao *dao;

signals:

};

#endif // EMPLOYEESERVICE_H
