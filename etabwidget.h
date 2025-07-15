#pragma once

#include <QTabBar>
#include <QTabWidget>
#include <QWidget>

class ETabBar : public QTabBar
{
    Q_OBJECT
public:
    ETabBar(QWidget *parent = nullptr);

protected:
    QSize tabSizeHint(int index) const;

private slots:
};

class ETabWidget : public QTabWidget
{
    Q_OBJECT
public:
    ETabWidget(bool editable = false, const QString &widgetName = "", QWidget *parent = nullptr);

    /// \brief Method adds tabs as it does the default QTabBar while initially creating
    int addTab(QWidget *widget, const QString &caption);
    /// \brief Sets widget to tab newly created (must be called when receiving signal newTabCreated)
    void setTabWidget(int tabIndex, QWidget *widget = nullptr, const QString &caption = "");

signals:
    /// \brief Signal when new tab has been created to set the widget
    void newTabCreated(int index);

private:
    bool m_isEditable;

private slots:
    void closeTab(int index);
    void tabClicked(int index);
};
