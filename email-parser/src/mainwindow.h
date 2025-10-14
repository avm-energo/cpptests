#pragma once
#include "mailgetter.h"

#include <QMainWindow>
#include <QStandardItemModel>
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

signals:

private slots:
    void setTEWithNewHeaders();
    void sendMessage(const QModelIndex &index);

private:
    QMap<QString, MailGetter::EMail> m_mails;
    QStandardItemModel *m_model;
};
