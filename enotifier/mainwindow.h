#pragma once

#include <QMainWindow>

class MainWindow : public QMainWindow
{
public:
    explicit MainWindow(QWidget *parent = nullptr);

signals:

private slots:
    void showNotifiers();
};
