#include "enotifier.h"

#include <QCoreApplication>
#include <QDebug>
#include <QFont>
#include <QLabel>
#include <QPaintEvent>
#include <QPainter>
#include <QPropertyAnimation>
#include <QTimer>

namespace
{
const QColor FILL_COLOR(66, 68, 70);
const QColor TEXT_COLOR(188, 190, 191);

const QFont FONT("Segoe UI", 16);
const int DISPLAY_TIME = 1500;
}

ENotifier::ENotifier(const QString &text, QWidget *parent) : ENotifier(text, FONT, DISPLAY_TIME, parent)
{
}

ENotifier::ENotifier(const QString &text, const QFont &font, int milliseconds, QWidget *parent)
    : QWidget(parent), m_label(text), m_opacity(1.0), m_milliseconds(milliseconds)
{
    setFont(font);

    m_label.prepare(QTransform(), font);
    setWindowFlags(windowFlags() | Qt::FramelessWindowHint | Qt::WindowStaysOnTopHint);

    if (parent)
    {
        QPoint offset(m_label.size().width() / 2 + 20, m_label.size().height() / 2 + 20);
        setGeometry(QRect(parent->rect().center() - offset, parent->rect().center() + offset));
    }
    else
        resize(270, 80);
}

ENotifier::~ENotifier()
{
}

void ENotifier::showImmediatly()
{
    show();
    QCoreApplication::processEvents();
}

void ENotifier::run()
{
    show();
    update();
    QTimer::singleShot(m_milliseconds, this, &ENotifier::fadeOut);
}

void ENotifier::fadeOut()
{
    QPropertyAnimation *animation = new QPropertyAnimation(this, "opacity", this);
    connect(animation, &QPropertyAnimation::finished, this, &ENotifier::deleteLater);

    animation->setDuration(500);
    animation->setStartValue(1.);
    animation->setEndValue(0.);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

void ENotifier::setOpacity(qreal opacity)
{
    m_opacity = opacity;
    update();
}

qreal ENotifier::opacity() const
{
    return m_opacity;
}

void ENotifier::showMessage(const QString &message, const QFont &font, int milliseconds, QWidget *parent)
{
    (new ENotifier(message, font, milliseconds, parent))->run();
}

void ENotifier::showMessage(const QString &message, QWidget *parent)
{
    showMessage(message, FONT, parent);
}

void ENotifier::showMessage(const QString &message, const QFont &font, QWidget *parent)
{
    showMessage(message, font, DISPLAY_TIME, parent);
}

void ENotifier::paintEvent(QPaintEvent *event)
{
    QPainter p(this);

    p.setOpacity(m_opacity);
    p.fillRect(event->rect(), FILL_COLOR);
    p.setPen(TEXT_COLOR);
    p.drawRect(event->rect().adjusted(0, 0, -1, -1));
    p.setFont(font());

    QSize halfSize = m_label.size().toSize() / 2;
    p.drawStaticText(rect().center() -= QPoint(halfSize.width(), halfSize.height()), m_label);
}
