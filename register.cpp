#include "register.h"
#include "ui_register.h"

Register::Register(QWidget *parent) :
    QDialog(parent),
    ui(new Ui::Register)
{
    ui->setupUi(this);
    cc=new CameraCapture();
    cc->openCamera();
    ui->label->setLayout(new QVBoxLayout);
    ui->label->layout()->addWidget(cc->getFinder());

    ui->pushButton_cancel->setEnabled(false);
    ui->pushButton_register->setEnabled(false);

    BaiduConfig::instance();
    connect(&BaiduConfig::instance(),&BaiduConfig::addFaceReady,this,&Register::onAddFaceReady);
}

Register::~Register()
{
    cc->closeCamera();
    delete cc;
    delete ui;
}

void Register::on_pushButton_ok_clicked()
{
    //抓取当前帧
    QImage img=ui->label->grab().toImage();
    BaiduConfig::instance().image=img;

    //关闭摄像机抓取，将帧投射
    cc->closeCamera();
    ui->label->setScaledContents(true);
    ui->label->setPixmap(QPixmap::fromImage(img));

    ui->pushButton_ok->setEnabled(false);
    ui->pushButton_cancel->setEnabled(true);
    ui->pushButton_register->setEnabled(true);

    BaiduConfig::instance().image=img;

    QMessageBox::information(this,"信息","图像已确认");
}

void Register::on_pushButton_cancel_clicked()
{
    //清空label
    ui->label->clear();

    cc->openCamera();
    ui->label->layout()->addWidget(cc->getFinder());

    ui->pushButton_ok->setEnabled(true);
    ui->pushButton_cancel->setEnabled(false);
    ui->pushButton_register->setEnabled(false);

    BaiduConfig::instance().image=QImage();

    QMessageBox::information(this,"信息","请重新确认图像");
}

void Register::on_pushButton_register_clicked()
{
    if(ui->lineEdit_id->text().isEmpty() || ui->lineEdit_name->text().isEmpty() || ui->lineEdit_department->text().isEmpty()){
        QMessageBox::information(this,"警告","输入不能为空");
        return;
    }
    if(ui->label->pixmap()->isNull() || BaiduConfig::instance().image.isNull()){
        QMessageBox::information(this,"警告","未确认图像");
        return;
    }
    QString id=ui->lineEdit_id->text();
    QString department=ui->lineEdit_department->text();
    BaiduConfig::instance().request_addFace(id,department);
}

void Register::onAddFaceReady(QJsonObject json){
    if(json["error_code"].toInt()==0){
        QMessageBox::information(this,"信息","员工添加成功");

    }
    else{
        QMessageBox::warning(this,"警告",json["error_msg"].toString());
    }

    ui->pushButton_ok->setEnabled(true);
    ui->pushButton_cancel->setEnabled(false);
    ui->pushButton_register->setEnabled(false);
    ui->lineEdit_id->clear();
    ui->lineEdit_name->clear();
    ui->lineEdit_department->clear();
    //清空label
    ui->label->clear();

    cc->openCamera();
    ui->label->layout()->addWidget(cc->getFinder());

}

void Register::on_pushButton_exit_clicked()
{
    close();
}
