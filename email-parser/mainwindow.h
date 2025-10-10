#pragma once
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

private:
    QStandardItemModel *m_model;
};
