#include "giaodiendangnhap.h"
#include <QApplication>

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    GiaodienDangNhap login;
    login.show();

    return a.exec();
}
