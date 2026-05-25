#ifndef REGISTER_H
#define REGISTER_H

#include <QDialog>
#include "cameracapture.h"
#include<QImage>
#include "baiduconfig.h"
#include<QMessageBox>
namespace Ui {
class Register;
}

class Register : public QDialog
{
    Q_OBJECT

public:
    explicit Register(QWidget *parent = nullptr);
    ~Register();

private slots:
    void on_pushButton_ok_clicked();

    void on_pushButton_cancel_clicked();

    void on_pushButton_register_clicked();

    void on_pushButton_exit_clicked();

    void onAddFaceReady(QJsonObject json);

private:
    Ui::Register *ui;
    CameraCapture *cc;
};

#endif // REGISTER_H
