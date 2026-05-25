#ifndef BAIDUCONFIG_H
#define BAIDUCONFIG_H

#include <QObject>
#include<QNetworkAccessManager>
#include<QNetworkReply>
#include<QNetworkRequest>
#include<QDir>
#include<QFile>
#include<QSettings>
#include<QJsonDocument>
#include<QJsonArray>
#include<QJsonObject>
#include<QJsonValue>
#include<QImage>
#include<QBuffer>
#include<QDateTime>
class BaiduConfig : public QObject
{
    Q_OBJECT
public:
    explicit BaiduConfig(QObject *parent = nullptr);

    static BaiduConfig& instance();

    BaiduConfig(const BaiduConfig&)=delete;
    BaiduConfig& operator=(const BaiduConfig&)=delete;

    QString API_Key="";
    QString Secret_Key="";

    //图像处理
    QImage image;//当前处理图像缓存
    QString imageName;
    QString imagePath;

    void loadConfig();

    //获取access_token
    void request_access_token();

    void request_faceDectect();

    void request_faceSearch();

    void request_addFace(QString id,QString department);



private:
    QString iniPath; //配置文件路径

    QString access_token; //api访问令牌

    QNetworkAccessManager *tokenManager; //令牌获取管理器
    QNetworkAccessManager *faceDectectManager; //人脸检测api管理器
    QNetworkAccessManager *faceSearchManager; //人脸搜索api管理器
    QNetworkAccessManager *addFaceManager;

    //百度api配置参数
    const QString baiduUrl="https://aip.baidubce.com/oauth/2.0/token?";



    //系统状态标志
    bool flag=true;

    //图形转换base64
    QString imageToString(const QImage &);

    void onFaceDectectReply(QNetworkReply *reply);

    void onFaceSearchReply(QNetworkReply *reply);

    void onAddFaceReply(QNetworkReply *reply);

    //判断token是否已经过期
    bool isTokenExpired();

    QString ima;//base64编码的图像数据


signals:
    void dectectReady(QJsonObject result);

    void searchReady(QJsonObject result);

    void addFaceReady(QJsonObject result);


};

#endif // BAIDUCONFIG_H
