/* class ETabWidget is the editable tab widget with closable tabs and always live tab "plus" to create
 * new tab each time the user clicked it. To use this class one should implement the following:
 * 1) create ETabWidget with true argument:
 *       ETabWidget *etw = new ETabWidget(true);
 * 2) connect the signal newTabCreated of etw to the slot that creates new tab widget:
 *       connect(etw, &ETabWidget::newTabCreated, this, &MainWindow::setNewWidget);
 * 3) call setTabWidget to newly created tab in the slot:
 *       ETabWidget *etw = qobject_cast<ETabWidget *>(sender());
 *           if (etw != nullptr)
 *           {
 *               ... create new widget w ...
 *               etw->setTabWidget(index, w, "New tab");
 *           }
 */

#include "etabwidget.h"

ETabWidget::ETabWidget(bool editable, const QString &widgetName, QWidget *parent) : QTabWidget(parent)
{
    ETabBar *bar = new ETabBar;
    setTabBar(bar);
    setObjectName(widgetName);
    m_isEditable = editable;
    setTabsClosable(m_isEditable);
    if (m_isEditable)
    {
        connect(this, &ETabWidget::tabCloseRequested, this, &ETabWidget::closeTab);
        insertTab(0, new QWidget, "+");
        tabBar()->setTabButton(0, QTabBar::RightSide, nullptr);
        tabBar()->connect(tabBar(), &QTabBar::tabBarClicked, this, &ETabWidget::tabClicked);
    }
}

int ETabWidget::addTab(QWidget *widget, const QString &caption)
{
    if (m_isEditable)
    {
        int newTabIndex = count() - 1;
        insertTab(newTabIndex, widget, caption);
        return newTabIndex;
    }
    else
        return QTabWidget::addTab(widget, caption);
}

void ETabWidget::setTabWidget(int tabIndex, QWidget *widget, const QString &caption)
{
    int currentindex = currentIndex();
    removeTab(tabIndex);
    insertTab(tabIndex, widget, caption);
    setCurrentIndex(currentindex);
}

void ETabWidget::closeTab(int index)
{
    int plusTabIndex = count() - 1;
    if ((tabBar()->count() > 1) && (index != plusTabIndex))
        removeTab(index);
}

void ETabWidget::tabClicked(int index)
{
    int plusTabIndex = count() - 1;
    if (index == plusTabIndex)
    {
        insertTab(plusTabIndex, new QWidget, "@");
        emit newTabCreated(plusTabIndex);
        setCurrentIndex(plusTabIndex);
    }
}

ETabBar::ETabBar(QWidget *parent) : QTabBar(parent)
{
}

QSize ETabBar::tabSizeHint(int index) const
{
    int plusIndex = count() - 1;
    if (index == plusIndex)
    {
        return fontMetrics().boundingRect(tabText(index)).size() + QSize(20, 20);
    }
    else
        return QTabBar::tabSizeHint(index);
}
