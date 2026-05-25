#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "searchresultview.h"
#include"register.h"
#include<QVBoxLayout>
#include<QMessageBox>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    cc=new CameraCapture(this);

    cc->openCamera();
    setViewFinder();

    BaiduConfig::instance();

    connect(&BaiduConfig::instance(),&BaiduConfig::dectectReady,this,&MainWindow::onDectectReady);
    connect(&BaiduConfig::instance(),&BaiduConfig::searchReady,this,&MainWindow::onSearchReady);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete cc;

}



void MainWindow::on_pushButton_face_clicked()
{   

    ui->textEdit->clear();

    //直接抓取摄像头预览画面
    QImage img = ui->label_face->grab().toImage();

    // 判断是否抓到图
    if (img.isNull()) {
        QMessageBox::warning(this, "错误", "未抓取到画面！");
        return;
    }
    BaiduConfig::instance().image=img;

    //人脸信息查询
    BaiduConfig::instance().request_faceDectect();

    //人脸搜索
    BaiduConfig::instance().request_faceSearch();


}

void MainWindow::onDectectReady(QJsonObject json){
    if (json.isEmpty()) {
        qDebug()<<"json为空";
        return;
    }

                if(json["error_code"].toInt()!=0){
                    ui->textEdit->append(json["error_msg"].toString());
                    return;
                }
                //获取result的json
                QJsonObject result=json["result"].toObject();
                //获取face_list数组
                QJsonArray faceArray=result["face_list"].toArray();
                if(faceArray.isEmpty()){
                    ui->textEdit->append("未检测到人脸");
                    return;
                }
                //本次使用的是单人脸，获取第一个人脸
                QJsonObject face=faceArray[0].toObject();

                //age,gender,emotion,glasses,expression,face_shape
                //年龄
                double age=face["age"].toDouble();
                ui->textEdit->append(QString("年龄: %1").arg(age));

                //性别-type，probability
                QJsonObject gender=face["gender"].toObject();
                QString gender_type=gender["type"].toString();
                QString genderStr;
                if(gender_type=="male"){genderStr="男性";}
                else if(gender_type=="female"){genderStr="女性";}
                ui->textEdit->append(QString("性别: %1").arg(genderStr));

                //emotion-type,probability
                QJsonObject emotion=face["emotion"].toObject();
                QString emotion_type=emotion["type"].toString();
                QString emoStr;
                if(emotion_type=="angry"){emoStr="愤怒";}
                else if(emotion_type=="disgust"){emoStr="厌恶";}
                else if(emotion_type=="fear"){emoStr="恐惧";}
                else if(emotion_type=="happy"){emoStr="高兴";}
                else if(emotion_type=="sad"){emoStr="伤心";}
                else if(emotion_type=="surprise"){emoStr="惊讶";}
                else if(emotion_type=="neutral"){emoStr="无表情";}
                else if(emotion_type=="pouty"){emoStr="撅嘴";}
                else if(emotion_type=="grimace"){emoStr="鬼脸";}
                ui->textEdit->append(QString("心情: %1").arg(emoStr));

                //glasses-type,probability
                QJsonObject glasses=face["glasses"].toObject();
                QString glasses_type=glasses["type"].toString();
                QString glassStr;
                if(glasses_type=="none"){glassStr="无眼镜";}
                else if(glasses_type=="common"){glassStr="普通眼镜";}
                else if(glasses_type=="sun"){glassStr="墨镜";}
                ui->textEdit->append(QString("眼镜: %1").arg(glassStr));

                //expression-type,probability
                QJsonObject expression=face["expression"].toObject();
                QString expression_type=expression["type"].toString();
                QString expressionStr;
                if(expression_type=="none"){expressionStr="不笑";}
                else if(expression_type=="smile"){expressionStr="微笑";}
                else if(expression_type=="laugh"){expressionStr="大小";}
                ui->textEdit->append(QString("表情: %1").arg(expressionStr));

                //face_shape-type,probability
                QJsonObject face_shape=face["face_shape"].toObject();
                QString face_shape_type=face_shape["type"].toString();
                QString face_shapeStr;
                if(face_shape_type=="square"){face_shapeStr="正方形";}
                else if(face_shape_type=="triangle"){face_shapeStr="三角形";}
                else if(face_shape_type=="oval"){face_shapeStr="椭圆";}
                else if(face_shape_type=="heart"){face_shapeStr="心形";}
                else if(face_shape_type=="round"){face_shapeStr="圆形";}
                ui->textEdit->append(QString("脸型: %1").arg(face_shapeStr));

}

void MainWindow::onSearchReady(QJsonObject json){
    if(json.isEmpty()){
        qDebug()<<"json为空";
        return;
    }

    //定时关闭考勤结果窗口
    SearchResultView *resultView=new SearchResultView(this);
    //设置成【窗口模态】，主窗口点不了
    resultView->setWindowModality(Qt::WindowModal);
    //关闭时自动删除自己，杜绝内存泄漏
    resultView->setAttribute(Qt::WA_DeleteOnClose);

    QTimer::singleShot(8000, resultView, &QWidget::close);
    //主线程阻塞前发出信号给resultview处理
    connect(this,&MainWindow::handleSearchResult,resultView,&SearchResultView::onhandleSearchResult);


    resultView->show();


    emit handleSearchResult(BaiduConfig::instance().image,json);

}

void MainWindow::on_pushButton_add_clicked()
{
    cc->closeCamera();

    Register *registerView=new Register(this);
    //设置窗口为窗口状态
    registerView->setWindowModality(Qt::WindowModal);
    //关闭窗口时删除该指针
    registerView->setAttribute(Qt::WA_DeleteOnClose);

    connect(registerView,&QDialog::finished,this,[this](){
        qDebug()<<"打开相机";

        cc->openCamera();
        setViewFinder();

    });

    registerView->show();

}

void MainWindow::on_pushButton_exit_clicked()
{
    cc->closeCamera();
    close();
}

void MainWindow::setViewFinder(){
    ui->label_face->setLayout(new QVBoxLayout);
    ui->label_face->layout()->addWidget(cc->getFinder());
}
