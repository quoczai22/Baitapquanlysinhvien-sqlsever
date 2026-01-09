#ifndef GIAODIENQUANLY_H
#define GIAODIENQUANLY_H

#include <QMainWindow>
#include <QSqlDatabase>
#include <QSqlQuery>

#include "ui_giaodienquanly.h"

class GiaodienQuanLy : public QMainWindow {
    Q_OBJECT

public:
    explicit GiaodienQuanLy(QWidget *parent = nullptr);

private slots:
    void themSinhVien();
    void xoaSinhVien();
    void suaSinhVien();
    void taiLai();

private:
    Ui::MainWindow_Quanly ui;
    QSqlDatabase db;
    void napDuLieu();
};

#endif
