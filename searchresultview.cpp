#include "searchresultview.h"
#include "ui_searchresultview.h"
#include<QDateTime>
#include<QJsonDocument>
#include<QJsonArray>
#include<QMessageBox>
SearchResultView::SearchResultView(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::SearchResultView)
{
    ui->setupUi(this);

    service=new EmployeeService();


}

SearchResultView::~SearchResultView()
{
    delete ui;
    delete service;
}

void SearchResultView::onhandleSearchResult(QImage image,QJsonObject result){
    ui->textEdit->clear();
    ui->label->clear();
    ui->label_2->clear();
    if(result["error_code"].toInt()==0){



        ui->textEdit->append(QString("打卡成功 %1").arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss")));

        QJsonObject json_result=result["result"].toObject();
        QJsonArray userList = json_result["user_list"].toArray();
        QJsonObject user=userList[0].toObject();

        QString department=user["group_id"].toString();
        QString userId=user["user_id"].toString();

        ui->textEdit->append(QString("工号 %1").arg(userId));
        ui->textEdit->append(QString("部门 %1").arg(department));

        ui->label->setPixmap(QPixmap::fromImage(image));
        ui->label->setScaledContents(true);
        ui->label_2->setPixmap(QPixmap(":/new/prefix1/success.png"));
        ui->label_2->setScaledContents(true);


        //打卡成功后，考情信息入库
        EmployeeEntity emp;
        emp.time=QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss");
        emp.em_id=userId;
        emp.em_department=department;

        qDebug()<<"ui层插入数据"<<emp.em_id<<" "<<emp.em_department<<" "<<emp.time;
        if(!service->add(emp)){
            qDebug()<<"插入考勤信息失败";
            return;
        }

    }
    else{
        ui->textEdit->append("打卡失败: ");
        ui->textEdit->append(result["error_msg"].toString());
        ui->label->setPixmap(QPixmap::fromImage(image));
        ui->label->setScaledContents(true);
        ui->label_2->setPixmap(QPixmap(":/new/prefix1/fail.png"));
        ui->label_2->setScaledContents(true);
    }
}
