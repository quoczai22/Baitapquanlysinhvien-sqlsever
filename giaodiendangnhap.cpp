#include "giaodiendangnhap.h"
#include "giaodienquanly.h"
#include "database.h"
#include <QMessageBox>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

GiaodienDangNhap::GiaodienDangNhap(QWidget *parent)
    : QMainWindow(parent) {
    ui.setupUi(this);

    connect(ui.pushButton_DangNhap, &QPushButton::clicked,
            this, &GiaodienDangNhap::onLoginClicked);
}

void GiaodienDangNhap::onLoginClicked() {
    Database db;
    if (!db.connect()) {
        QMessageBox::critical(this, "Lỗi", "Không thể kết nối đến cơ sở dữ liệu!");
        return;
    }

    QString username = ui.lineEdit_TenDangNhap->text().trimmed();
    QString password = ui.lineEdit_MatKhau->text().trimmed();

    QSqlQuery query(QSqlDatabase::database("MyConnection"));
    query.prepare("SELECT * FROM dbo.Users WHERE Username = :username AND Password = :password");
    query.bindValue(":username", username);
    query.bindValue(":password", password);

    if (!query.exec()) {
        QSqlError err = query.lastError();
        QString errorMsg = QString(
                               "❌ Lỗi truy vấn đăng nhập!\n"
                               "Error Type: %1\n"
                               "Error Text: %2"
                               ).arg(err.type())
                               .arg(err.text());

        qDebug() << errorMsg;
        QMessageBox::critical(this, "Lỗi chi tiết", errorMsg);
        return;
    }

    if (query.next()) {
        QMessageBox::information(this, "Thành công", "Đăng nhập thành công!");

        this->hide();
        GiaodienQuanLy *manager = new GiaodienQuanLy();
        manager->setAttribute(Qt::WA_DeleteOnClose);
        manager->show();

        connect(manager, &GiaodienQuanLy::destroyed, this, &GiaodienDangNhap::show);
    } else {
        QMessageBox::warning(this, "Lỗi đăng nhập", "Sai tên đăng nhập hoặc mật khẩu!");
    }
}
