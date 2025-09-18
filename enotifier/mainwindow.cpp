#include "mainwindow.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
MainWindow::MainWindow(QWidget *parent) : QMainWindow { parent }
{
    QWidget *w = new QWidget(this);
    QVBoxLayout *lyout = new QVBoxLayout;
    QLabel *lbl = new QLabel("some text");
    QPushButton *pb = new QPushButton("Show Notifiers");
    connect(pb, &QPushButton::clicked, this, &MainWindow::showNotifiers);
    lyout->addWidget(lbl);
    lyout->addWidget(pb);
    w->setLayout(lyout);
    setCentralWidget(w);
}

void MainWindow::showNotifiers() { }
