#ifndef SEARCHRESULTVIEW_H
#define SEARCHRESULTVIEW_H

#include <QDialog>
#include<QJsonObject>
#include<employeeentity.h>
#include<employeeservice.h>
class MainWindow;

namespace Ui {
class SearchResultView;
}

class SearchResultView : public QDialog
{
    Q_OBJECT

public:
    explicit SearchResultView(QWidget *parent = nullptr);
    ~SearchResultView();

    void onhandleSearchResult(QImage image,QJsonObject result);

private:
    Ui::SearchResultView *ui;
    EmployeeService *service;


};

#endif // SEARCHRESULTVIEW_H
