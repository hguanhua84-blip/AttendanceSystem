#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "cameracapture.h"
#include "baiduconfig.h"
#include<QJsonObject>
#include <QTimer>
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_pushButton_face_clicked();

    void on_pushButton_add_clicked();

    void on_pushButton_exit_clicked();

    void setViewFinder();

    void onDectectReady(QJsonObject json);

    void onSearchReady(QJsonObject json);

private:
    Ui::MainWindow *ui;

    CameraCapture *cc;

signals:
    void handleSearchResult(QImage image,QJsonObject result);
};
#endif // MAINWINDOW_H
