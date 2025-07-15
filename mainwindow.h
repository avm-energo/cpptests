#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QAbstractAnimation>
#include <QMainWindow>

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

signals:

private slots:
    void ohClicked();
    void ovClicked();
    void removeDuplicate(QAbstractAnimation::State state);
    void setNewWidget(int index);
    void showNotify();
    void showMessage();

private:
    bool isDupWidgetCreated;
    QWidget *m_dupWidget;
    int m_wX, m_wY, m_wH, m_wW;

    void createDuplicate();
};

#endif // MAINWINDOW_H
