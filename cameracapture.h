#ifndef CAMERACAPTURE_H
#define CAMERACAPTURE_H

#include <QObject>
#include<QCamera>
#include<QCameraInfo>
#include <QCameraViewfinder>
#include <QCameraImageCapture>
#include <QImage>
#include <QPixmap>
#include <QTimer>
#include<QVideoProbe>
#include<QLabel>

class CameraCapture : public QObject
{
    Q_OBJECT
public:
    explicit CameraCapture(QObject *parent = nullptr);
    ~CameraCapture();



    //打开摄像头
    bool openCamera();

    //关闭摄像头
    void closeCamera();

    QCameraViewfinder* getFinder();

//    //提供截图功能
//    void imageCapture();


private:
    //枚举摄像头设备
    QList<QCameraInfo> enumCameraDevices();

    //枚举摄像头支持的分辨率
    QList<QSize> enumCameraResolutions(const QCameraInfo &cameraInfo);


    QCamera *camera=nullptr;

    QLabel *displayLabel=nullptr;

    QCameraViewfinder *finder=nullptr;


    bool isCameraOpen=false;


signals:
    void frameReady(const QImage& image);


    void errorOccurred(const QString &msg);

//    void photoReady(QImage photo);
};

#endif // CAMERACAPTURE_H
