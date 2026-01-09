#include "database.h"
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>

bool Database::connect() {
    QString connectionName = "MyConnection";

    // Nếu kết nối đã tồn tại thì xóa đi
    if (QSqlDatabase::contains(connectionName)) {
        QSqlDatabase::removeDatabase(connectionName);
    }

    // Tạo kết nối mới
    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC", connectionName);

    QString connectionString = QStringLiteral(
        "Driver={ODBC Driver 18 for SQL Server};"
        "Server=LAPTOP-REROTUA3\\KQUOC;"
        "Database=QL_TaiKhoanQL_SV;"
        "Uid=sa;"
        "Pwd=KienQuoc@1704;"
        "TrustServerCertificate=yes;"
        "Encrypt=no;"
        );

    db.setDatabaseName(connectionString);

    if (!db.open()) {
        QSqlError err = db.lastError();
        QString errorMsg = QString(
                               "❌ Không kết nối được SQL Server!\n"
                               "Driver: %1\n"
                               "Database: %2\n"
                               "Error Type: %3\n"
                               "Error Text: %4"
                               ).arg(db.driverName(), db.databaseName())
                               .arg(err.type())
                               .arg(err.text());

        qDebug() << errorMsg;
        QMessageBox::critical(nullptr, "Lỗi kết nối", errorMsg);
        return false;
    }

    qDebug() << "✅ Kết nối SQL Server thành công với driver:" << db.driverName();
    return true;
}
