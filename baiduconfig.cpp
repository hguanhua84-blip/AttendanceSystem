#include "baiduconfig.h"

BaiduConfig::BaiduConfig(QObject *parent) : QObject(parent)
{
    tokenManager =new QNetworkAccessManager();
    faceDectectManager =new QNetworkAccessManager();
    faceSearchManager=new QNetworkAccessManager();
    addFaceManager=new QNetworkAccessManager();
    loadConfig();

    //处理token,过期了就更新并赋值
    if(isTokenExpired()){
        request_access_token();
        qDebug()<<"更新token";
    }
    else{
        QSettings setting(iniPath,QSettings::IniFormat);
        access_token=setting.value("token/access_token").toString();
    }

    //信号处理
    connect(faceDectectManager,&QNetworkAccessManager::finished,this,&BaiduConfig::onFaceDectectReply);
    connect(faceSearchManager,&QNetworkAccessManager::finished,this,&BaiduConfig::onFaceSearchReply);
    connect(addFaceManager,&QNetworkAccessManager::finished,this,&BaiduConfig::onAddFaceReply);
    //信号处理
    connect(tokenManager, &QNetworkAccessManager::finished, this, [this](QNetworkReply *reply) {
        if (reply->error() == QNetworkReply::NoError) {
            //处理json结果,转换utf-8并解释json
            QByteArray byte=reply->readAll();
            qDebug()<<"request_access_token结果："<<byte;
            QJsonDocument doc=QJsonDocument::fromJson(byte);
            if(doc.isObject()){
                QJsonObject json=doc.object();
                if(json.contains("access_token")){
                    //写入变量access_token
                    access_token=json.value("access_token").toString();
                    qDebug()<<"token值："<<access_token;
                    //保存在ini中
                    QSettings setting(iniPath,QSettings::IniFormat);
                    qDebug()<<iniPath;
                    setting.setValue("token/access_token",access_token);
                    setting.setValue("token/expires_in",json["expires_in"].toInt());
                    setting.setValue("token/fetch_time",QDateTime::currentDateTime().toString("yyyyMMddHHmmss"));
                }
                else if(json.contains("error")){
                    // 处理错误响应，例如 client_id/secret 错误
                    qDebug()<<"处理错误响应";
                    return;
                }
            }
        } else {
            qDebug() << "Error:" << reply->errorString();
            return;
        }
        reply->deleteLater();
    });
}

BaiduConfig& BaiduConfig::instance(){
    static BaiduConfig instance;
    return instance;
}

void BaiduConfig::loadConfig(){
    QString filePath=QDir::current().filePath("config.ini");
    iniPath=filePath;

    //配置不在就写一份
    if(!QFile::exists(iniPath)){
            qDebug()<<"ini不存在，创建"<<iniPath;
            QSettings setting(filePath,QSettings::IniFormat);
            setting.setValue("key/API_Key","WFCYUxPJ6SQowQopD0cz2AH1");
            setting.setValue("key/Secret_Key","6tixgclznxX9ZrXxxuZCVOYZVfUgZ02U");
    }

    //读取配置到内存
    QSettings setting(iniPath,QSettings::IniFormat);
    API_Key=setting.value("key/API_Key").toString();
    Secret_Key=setting.value("key/Secret_Key").toString();


}

//获取access_token
void BaiduConfig::request_access_token(){

    QByteArray p=QString("grant_type=client_credentials&client_id=%1&client_secret=%2").arg(API_Key).arg(Secret_Key).toLatin1();
    QNetworkRequest request;
    request.setUrl(QUrl(baiduUrl+p));
    tokenManager->get(request);
}

//图形转换base64
QString BaiduConfig::imageToString(const QImage &image){
    qDebug()<<"BaiduConfig中的image："<<image;
    QByteArray byteArray; //二进制数组
    QBuffer buffer(&byteArray); //内存缓冲区
    buffer.open(QIODevice::WriteOnly);
    image.save(&buffer,"PNG");
    QString base64Str=QString(byteArray.toBase64());
    buffer.close();
    return base64Str;
}

void BaiduConfig::request_faceDectect(){
    //判断token是否过期，更换token
    if(isTokenExpired()){
        request_access_token();
    }

    //处理图片
    ima=imageToString(image);


    QString url="https://aip.baidubce.com/rest/2.0/face/v3/detect?access_token="+access_token;

    //设置请求头
    QNetworkRequest request(url);
    request.setRawHeader("Content-Type","application/json");

    //构建参数
    QJsonObject params{
        {"image",ima},
        {"image_type","BASE64"},
        {"face_field","age,gender,emotion,glasses,expression,face_shape"}
    };

    //发送请求
    faceDectectManager->post(request,QJsonDocument(params).toJson());
}

void BaiduConfig::onFaceDectectReply(QNetworkReply *reply){
    if(reply->error()==QNetworkReply::NoError){
        QByteArray byte=reply->readAll();
        QJsonObject result={};
        qDebug()<<"返回结果："<<byte;
        QJsonDocument doc=QJsonDocument::fromJson(byte);
        if(doc.isObject()){
            result=doc.object();

            emit dectectReady(result);
            return;
        }
        else{
            qDebug()<<"request_faceDectect返回json失败";
            emit dectectReady(result);
            return;
        }
    }
    else{
        qDebug()<<"request_faceDectect请求失败 error: "<<reply->errorString();
        return;
    }
}


void BaiduConfig::request_faceSearch(){
    //判断token是否过期，更换token
    if(isTokenExpired()){
        request_access_token();
    }
    //处理图片
    ima=imageToString(image);

    QString url="https://aip.baidubce.com/rest/2.0/face/v3/search?access_token="+access_token;

    QNetworkRequest request(url);
    request.setRawHeader("Content-Type","application/json");

    QJsonObject params{
        {"image",ima},
        {"image_type","BASE64"},
        {"group_id_list","test"}
    };

    faceSearchManager->post(request,QJsonDocument(params).toJson());
}

void BaiduConfig::onFaceSearchReply(QNetworkReply *reply){
    if(reply->error()==QNetworkReply::NoError){
        QByteArray byte=reply->readAll();
        qDebug()<<byte;
        QJsonObject result={};
        QJsonDocument doc=QJsonDocument::fromJson(byte);
        if(doc.isObject()){
               result=doc.object();
               emit searchReady(result);
               return;
        }
        else{
            qDebug()<<"request_faceSearch返回json失败";
            return;
        }
    }
    else{
        qDebug()<<"request_faceSearch请求失败 error: "<<reply->errorString();
        return;
    }
}

//判断token是否已经过期
bool BaiduConfig::isTokenExpired(){

    //读取配置到内存
    QSettings setting(iniPath,QSettings::IniFormat);
    QString token=setting.value("token/access_token").toString();
    int expires_in=setting.value("token/expires_in").toInt();

    //setting.value() 返回的是 QVariant 类型，不能直接丢给 fromString！必须先转成 toString()！
    QDateTime fetch_time=QDateTime::fromString(setting.value("token/fetch_time").toString(),"yyyyMMddhhmmss");

    if(token.isEmpty()){
        return true;
    }
    if(!fetch_time.isValid()){
        return true;
    }
    QDateTime expireDT=fetch_time.addSecs(expires_in);

    return QDateTime::currentDateTime() > expireDT;
}

void BaiduConfig::request_addFace(QString id,QString department){
    if(isTokenExpired()){
        request_access_token();
    }

    ima=imageToString(image);

    QString url="https://aip.baidubce.com/rest/2.0/face/v3/faceset/user/add?access_token="+access_token;
    QNetworkRequest request(url);
    request.setRawHeader("Content-Type","application/json");
    QJsonObject params{
        {"image",ima},
        {"image_type","BASE64"},
        //后面用ui注入
        {"group_id",department},
        {"user_id",id}
    };

    addFaceManager->post(request,QJsonDocument(params).toJson());
}

void BaiduConfig::onAddFaceReply(QNetworkReply *reply){
    if(reply->error()==QNetworkReply::NoError){
        QByteArray byte=reply->readAll();
        qDebug()<<"addFcace结果："<<byte;
        QJsonObject result={};
        QJsonDocument doc=QJsonDocument::fromJson(byte);
        if(doc.isObject()){
            result=doc.object();
            emit addFaceReady(result);
            return;
        }
        else{
            qDebug()<<"request_addFace返回json失败";
            return;
        }
    }
    else{
        qDebug()<<"request_addFace请求失败 error: "<<reply->errorString();
        return;
    }
}
