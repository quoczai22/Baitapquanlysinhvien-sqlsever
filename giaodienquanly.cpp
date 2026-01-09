#include "giaodienquanly.h"
#include <QMessageBox>
#include <QSqlError>
#include <QSqlQuery>
#include <QTableWidgetItem>
#include <QDebug>

GiaodienQuanLy::GiaodienQuanLy(QWidget *parent) : QMainWindow(parent) {
    ui.setupUi(this);

    // Kết nối CSDL SQL Server với thông tin mới
    db = QSqlDatabase::addDatabase("QODBC");
    db.setDatabaseName(
        "Driver={ODBC Driver 18 for SQL Server};"
        "Server=LAPTOP-REROTUA3\\KQUOC;"
        "Database=QL_SinhVien;"
        "Uid=sa;"
        "Pwd=KienQuoc@1704;"
        "TrustServerCertificate=yes;"
        "Encrypt=no;"
    );

    if (!db.open()) {
        QSqlError err = db.lastError();
        QString errorMsg = QString(
            "❌ Không kết nối được CSDL!\n"
            "Driver: %1\n"
            "Database: %2\n"
            "Error Type: %3\n"
            "Error Text: %4"
        ).arg(db.driverName())
         .arg(db.databaseName())
         .arg(err.type())
         .arg(err.text());

        QMessageBox::critical(this, "Lỗi chi tiết", errorMsg);
        qDebug() << errorMsg;
        return;
    }

    qDebug() << "✅ Kết nối SQL Server thành công với driver:" << db.driverName();

    // Gắn sự kiện cho các nút
    connect(ui.pushButton,   &QPushButton::clicked, this, &GiaodienQuanLy::themSinhVien);
    connect(ui.pushButton_2, &QPushButton::clicked, this, &GiaodienQuanLy::xoaSinhVien);
    connect(ui.pushButton_3, &QPushButton::clicked, this, &GiaodienQuanLy::suaSinhVien);
    connect(ui.pushButton_4, &QPushButton::clicked, this, &GiaodienQuanLy::taiLai);

    // Nạp dữ liệu ban đầu
    napDuLieu();
}

// =======================================================
// Nạp dữ liệu từ CSDL vào QTableWidget
// =======================================================
void GiaodienQuanLy::napDuLieu() {
    ui.tableWidget->setRowCount(0);

    QSqlQuery query(db);
    if (!query.exec("SELECT MaSV, HoTen,MaLop,Nganh, NgaySinh, GioiTinh FROM SinhVien")){
        QMessageBox::warning(this, "Lỗi", "Không tải được dữ liệu!\n" + query.lastError().text());
        qDebug() << "❌ Lỗi truy vấn SELECT:" << query.lastError().text();
        return;
    }

    int row = 0;
    while (query.next()) {
        ui.tableWidget->insertRow(row);
        for (int col = 0; col < 6; col++) {
            ui.tableWidget->setItem(row, col, new QTableWidgetItem(query.value(col).toString()));
        }
        row++;
    }
}

// =======================================================
// Thêm sinh viên
// =======================================================
void GiaodienQuanLy::themSinhVien() {
    QString maSV     = ui.lineEdit->text().trimmed();
    QString hoTen    = ui.lineEdit_2->text().trimmed();
    QString lop      = ui.lineEdit_3->text().trimmed();
    QString nganh    = ui.lineEdit_4->text().trimmed();
    QString ngaySinh = ui.dateEdit->date().toString("yyyy-MM-dd");
    QString gioiTinh = ui.radioButton->isChecked() ? "Nữ" : "Nam";

    if (maSV.isEmpty() || hoTen.isEmpty()) {
        QMessageBox::warning(this, "Thiếu dữ liệu", "Vui lòng nhập đầy đủ Mã SV và Họ tên!");
        return;
    }

    QSqlQuery query(db);
    query.prepare("INSERT INTO SinhVien (MaSV, HoTen, MaLop, Nganh, NgaySinh, GioiTinh) "
                  "VALUES (?, ?, ?, ?, ?, ?)");
    query.addBindValue(maSV);
    query.addBindValue(hoTen);
    query.addBindValue(lop);
    query.addBindValue(nganh);
    query.addBindValue(ngaySinh);
    query.addBindValue(gioiTinh);

    if (!query.exec()) {
        QMessageBox::warning(this, "Lỗi", "Không thêm được vào CSDL!\n" + query.lastError().text());
        qDebug() << "❌ Lỗi truy vấn INSERT:" << query.lastError().text();
        return;
    }

    napDuLieu();
}

// =======================================================
// Xóa sinh viên
// =======================================================
void GiaodienQuanLy::xoaSinhVien() {
    int row = ui.tableWidget->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Chọn sinh viên", "Vui lòng chọn một sinh viên để xoá!");
        return;
    }

    QString maSV = ui.tableWidget->item(row, 0)->text();

    QSqlQuery query(db);
    query.prepare("DELETE FROM students WHERE MaSV = ?");
    query.addBindValue(maSV);

    if (!query.exec()) {
        QMessageBox::warning(this, "Lỗi", "Không xoá được trong CSDL!\n" + query.lastError().text());
        qDebug() << "❌ Lỗi truy vấn DELETE:" << query.lastError().text();
        return;
    }

    napDuLieu();
}

// =======================================================
// Sửa sinh viên
// =======================================================
void GiaodienQuanLy::suaSinhVien() {
    int row = ui.tableWidget->currentRow();
    if (row < 0) {
        QMessageBox::warning(this, "Chọn sinh viên", "Vui lòng chọn một sinh viên để sửa!");
        return;
    }

    QString maSV     = ui.lineEdit->text().trimmed();
    QString hoTen    = ui.lineEdit_2->text().trimmed();
    QString lop      = ui.lineEdit_3->text().trimmed();
    QString nganh    = ui.lineEdit_4->text().trimmed();
    QString ngaySinh = ui.dateEdit->date().toString("yyyy-MM-dd");
    QString gioiTinh = ui.radioButton->isChecked() ? "Nữ" : "Nam";

    QSqlQuery query(db);
    query.prepare("UPDATE students SET HoTen=?, Lop=?, Nganh=?, NgaySinh=?, GioiTinh=? WHERE MaSV=?");
    query.addBindValue(hoTen);
    query.addBindValue(lop);
    query.addBindValue(nganh);
    query.addBindValue(ngaySinh);
    query.addBindValue(gioiTinh);
    query.addBindValue(maSV);

    if (!query.exec()) {
        QMessageBox::warning(this, "Lỗi", "Không sửa được trong CSDL!\n" + query.lastError().text());
        qDebug() << "❌ Lỗi truy vấn UPDATE:" << query.lastError().text();
        return;
    }

    napDuLieu();
}

// =======================================================
// Tải lại dữ liệu
// =======================================================
void GiaodienQuanLy::taiLai() {
    napDuLieu();
}
