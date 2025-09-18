#include "mainwindow.h"

#include "derivedclass.h"
#include "enotifier.h"
#include "etabwidget.h"
#include "slideframe/slideframe.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QPropertyAnimation>
#include <QPushButton>
#include <QTabWidget>
#include <QTimer>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent)
{
    QWidget *mainWidget = new QWidget;
    VirtualBaseClass *dc = new DerivedClass;

    isDupWidgetCreated = false;
    QTabWidget *tw = new QTabWidget;
    QVBoxLayout *mainLayout = new QVBoxLayout;
    QVBoxLayout *lyout = new QVBoxLayout;
    QHBoxLayout *hlyout = new QHBoxLayout;

    QLabel *lbl = new QLabel("12345");
    hlyout->addWidget(lbl);
    QPushButton *pb = new QPushButton("Over here");
    connect(pb, &QPushButton::clicked, this, &MainWindow::ohClicked);
    connect(pb, &QPushButton::clicked, dc, &VirtualBaseClass::slotFunc);
    lyout->addWidget(pb);
    pb = new QPushButton("Over there");
    connect(pb, &QPushButton::clicked, this, &MainWindow::ovClicked);
    lyout->addWidget(pb);
    hlyout->addLayout(lyout);
    QWidget *w = new QWidget;
    w->setLayout(hlyout);
    w->setObjectName("widget");
    tw->addTab(w, "12345");
    mainLayout->addWidget(tw);
    pb = new QPushButton("Check Notifier");
    connect(pb, &QPushButton::clicked, this, &MainWindow::showNotify);
    mainLayout->addWidget(pb);
    pb = new QPushButton("Check SlideNotify");
    connect(pb, &QPushButton::clicked, this, &MainWindow::showMessage);
    mainLayout->addWidget(pb);

    ETabWidget *etw = new ETabWidget(true);
    etw->addTab(new QWidget, "%");
    etw->addTab(new QWidget, "^");
    mainLayout->addWidget(etw);

    SlideFrame::setInstance(this);
    // SA::SlideFrame *notify = SA::SlideFrame::frame(this);
    // mainLayout->addWidget(notify);
    // notify->raise();

    mainWidget->setLayout(mainLayout);
    setCentralWidget(mainWidget);

    connect(etw, &ETabWidget::newTabCreated, this, &MainWindow::setNewWidget);
}

void MainWindow::ohClicked()
{
    if (!isDupWidgetCreated)
    {
        createDuplicate();
        QPropertyAnimation *ani = new QPropertyAnimation(m_dupWidget, "geometry");
        ani->setDuration(500);
        ani->setStartValue(QRect(m_wX, m_wY, m_wW, m_wH));
        ani->setEndValue(QRect(m_wX, m_wY, m_wW + 50, m_wH + 50));
        ani->start();
    }
}

void MainWindow::ovClicked()
{
    if (isDupWidgetCreated)
    {
        QPropertyAnimation *ani = new QPropertyAnimation(m_dupWidget, "geometry");
        ani->setDuration(500);
        ani->setStartValue(QRect(m_wX, m_wY, m_wW + 50, m_wH + 50));
        ani->setEndValue(QRect(m_wX, m_wY, m_wW, m_wH));
        connect(ani, &QPropertyAnimation::stateChanged, this, &MainWindow::removeDuplicate);
        ani->start();
    }
}

void MainWindow::removeDuplicate(QAbstractAnimation::State state)
{
    if (state == QAbstractAnimation::Stopped)
    {
        m_dupWidget->close();
        isDupWidgetCreated = false;
    }
}

void MainWindow::setNewWidget(int index)
{
    ETabWidget *etw = qobject_cast<ETabWidget *>(sender());
    if (etw != nullptr)
    {
        QWidget *w = new QWidget;
        QVBoxLayout *lyout = new QVBoxLayout;
        QLabel *lbl = new QLabel("Hello there!");
        lyout->addWidget(lbl);
        w->setLayout(lyout);
        etw->setTabWidget(index, w, "New tab");
    }
}

void MainWindow::showNotify()
{
    ENotifier::showMessage("Pushbutton clicked", this);
}

void MainWindow::showMessage()
{
    SlideFrame::instance()->error("Simple error template");
    QTimer::singleShot(1500, this, [=] { SlideFrame::instance()->warning("Simple warning message"); });
    // QTimer::singleShot(1500, this, [=] { SA::SlideFrame::information("Simple information message"); });
}

void MainWindow::createDuplicate()
{
    QVBoxLayout *lyout = new QVBoxLayout;
    QHBoxLayout *hlyout = new QHBoxLayout;
    QWidget *w = this->findChild<QWidget *>("widget");
    m_dupWidget = new QWidget(nullptr);
    m_dupWidget->setAttribute(Qt::WA_DeleteOnClose);
    QLabel *lbl = new QLabel("12345");
    hlyout->addWidget(lbl);
    QPushButton *pb = new QPushButton("Over here");
    connect(pb, &QPushButton::clicked, this, &MainWindow::ohClicked);
    lyout->addWidget(pb);
    pb = new QPushButton("Over there");
    connect(pb, &QPushButton::clicked, this, &MainWindow::ovClicked);
    lyout->addWidget(pb);
    hlyout->addLayout(lyout);
    m_dupWidget->setLayout(hlyout);
    m_wX = w->mapToGlobal(w->pos()).x();
    m_wY = w->mapToGlobal(w->pos()).y();
    m_wH = w->rect().height();
    m_wW = w->rect().width();
    m_dupWidget->setGeometry(w->rect());
    m_dupWidget->move(w->mapToGlobal(w->pos()));
    m_dupWidget->show();
    isDupWidgetCreated = true;
}
