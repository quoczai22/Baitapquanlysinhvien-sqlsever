#ifndef GIAODIENDANGNHAP_H
#define GIAODIENDANGNHAP_H

#include <QMainWindow>
#include "ui_giaodiendangnhap.h"

class GiaodienDangNhap : public QMainWindow {
    Q_OBJECT

public:
    explicit GiaodienDangNhap(QWidget *parent = nullptr);

private slots:
    void onLoginClicked();

private:
    Ui::MainWindow_Dangnhap ui;
};

#endif // GIAODIENDANGNHAP_H
