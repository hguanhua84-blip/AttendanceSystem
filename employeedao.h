#ifndef EMPLOYEEDAO_H
#define EMPLOYEEDAO_H

#include <QObject>
#include<dbmanager.h>
#include<employeeentity.h>
class EmployeeDao : public QObject
{
    Q_OBJECT
public:
    explicit EmployeeDao(QObject *parent = nullptr);

    bool insertEmp(const EmployeeEntity& emp);

signals:

};

#endif // EMPLOYEEDAO_H
