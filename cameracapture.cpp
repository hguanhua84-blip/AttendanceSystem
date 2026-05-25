#include "cameracapture.h"

CameraCapture::CameraCapture(QObject *parent) : QObject(parent)
{

}
CameraCapture::~CameraCapture(){
    closeCamera();
}
//打开摄像头
bool CameraCapture::openCamera(){
    //如果已经打开，返回
    if(isCameraOpen){
        qWarning()<<"摄像头已经打开";
        return true;
    }

    QList<QCameraInfo> info=enumCameraDevices();
    if(info.isEmpty()){
        errorOccurred("无可用摄像头");
        return false;
    }
    //此次项目默认使用第一个摄像头，使用最大分辨率
    //创建摄像头对象
    camera=new QCamera(info[0],this);

    //获取摄像头的分辨率
    QList<QSize> sizeList=enumCameraResolutions(info[0]);
    if(sizeList.isEmpty()){
        errorOccurred("摄像头无分辨率");
        return false;
    }
    //按分辨率从大到小排序
    std::sort(sizeList.begin(),sizeList.end(),[](const QSize &a,const QSize &b){
        return a.width()*a.height()>b.width()*b.height();
    });
    //默认使用最大分辨率
    QCameraViewfinderSettings settings;
    settings.setResolution(sizeList[0]);
    camera->setViewfinderSettings(settings);

    //创建取景器并绑定,camera画面输出到finder中
    finder=new QCameraViewfinder();
    camera->setViewfinder(finder);

    camera->start();
    isCameraOpen=true;
    return true;

}

//关闭摄像头
void CameraCapture::closeCamera(){
    if(finder){
        finder->disconnect();
        finder->deleteLater();
        finder=nullptr;
    }
    if(camera){
        camera->stop();
        camera->disconnect();
        camera->deleteLater();
        camera=nullptr;
    }
    isCameraOpen=false;
}


//枚举摄像头设备
QList<QCameraInfo> CameraCapture::enumCameraDevices(){
    QList<QCameraInfo> info=QCameraInfo::availableCameras();


    for(auto i:info){
        qDebug()<<i.description();
    }

    //此项目默认使用第一个摄像头
    return info;
}

//枚举摄像头支持的分辨率
QList<QSize> CameraCapture::enumCameraResolutions(const QCameraInfo &cameraInfo){
    //临时创建摄像头获取支持的分辨率
    QCamera temp(cameraInfo);
    temp.load();

    //获取支持的分辨率
    QList<QSize> sizeList=temp.supportedViewfinderResolutions();

    for(auto i:sizeList){
        qDebug()<<i;
    }
    return sizeList;
}


QCameraViewfinder* CameraCapture::getFinder(){
    return this->finder;
}








