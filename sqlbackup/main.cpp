#include <QCoreApplication>
#include <QProcess>
#include <QSqlError>
#include <QSqlQuery>
#include <QtDebug>

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    QSqlDatabase db = QSqlDatabase::addDatabase("QODBC");
    QString dns
        = QString(
            "Driver={SQL Server Native Client " "11.0};Server=VIRTUAL-10X64-2\\SQLEXPRESS;" "Databa"
                                                                                            "se="
                                                                                            "zam_" "Obluch;Uid=sa;Pwd=123;");
    db.setDatabaseName(dns);

    if (!db.open()) {
        qDebug() << "Database connection failed:" << db.lastError().text();
    } else {
        qDebug() << "Database connected successfully!";
    }
    QSqlQuery query(db);
    query.exec(
        "BACKUP DATABASE [zam_Obluch] TO DISK = N'C:/Temp/zam_Obluch_daily.bak' WITH " "NOFORMAT, " "INIT, NAME = N'zam_Obluch-Full Database Backup', SKIP, NOREWIND, " "NOUNLOAD, STATS = 10");

    // a.exec();
}
