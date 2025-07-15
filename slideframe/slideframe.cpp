/*
 *
 * Copyright (C) 2015  Dimka Novikov, to@dimkanovikov.pro
 * Copyright (C) 2025  AVM-Energo, support@avmenergo.ru
 *
 */

#include "slideframe.h"

#include "animation.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QToolButton>

using namespace SA;

SlideFrame *SA::SlideFrame::s_frame = nullptr;

SlideFrame::SlideFrame(QWidget *parent) : QFrame(parent)
{
    m_msgCount = 0;
    m_frameAnimation = new FrameAnimation(this);
    // setStyleSheet("background-color: white;");
    // setFrameShape(QFrame::NoFrame);
    m_layout = new QVBoxLayout(this);
    QLabel *message = new QLabel("msg", this);
    m_layout->addWidget(message);
    m_layout->addWidget(new QLabel("text"));
    m_layout->addWidget(new QLabel("text"));
    m_layout->addWidget(new QLabel("text"));
    m_layout->setContentsMargins(QMargins());

    m_layout->setSpacing(0);
    setLayout(m_layout);
    hide();
}

void SlideFrame::initParentWidgetInFrameAnimation()
{
    m_frameAnimation->init();
}

void SlideFrame::addMessage(int msgType, const QString &msg)
{
    // if (m_msgCount == 0)
    m_frameAnimation->slideIn();
    QTimer::singleShot(5000, this, [=] { m_frameAnimation->slideOut(); });

    /*    QWidget *messageWidget = new QWidget(this);
        QLabel *message = new QLabel(msg, messageWidget);
        message->setProperty("index", m_msgCount++);
        message->setStyleSheet("background-color: #232323; color: white;");
        message->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        message->setWordWrap(true);
        QToolButton *typeIcon = new QToolButton(messageWidget);
        if (msgType == MessageTypes::ERROR)
            typeIcon->setIcon(QIcon(":/images/err-hex.svg"));
        else if (msgType == MessageTypes::INFORMATION)
            typeIcon->setIcon(QIcon(":/images/info-hex.svg"));
        else if (msgType == MessageTypes::WARNING)
            typeIcon->setIcon(QIcon(":/images/warn-hex.svg"));
        QToolButton *close = new QToolButton(messageWidget);
        close->setIcon(QIcon(":/close.png"));

        QHBoxLayout *layout = new QHBoxLayout(messageWidget);
        layout->addWidget(typeIcon);
        layout->addWidget(message);
        layout->addWidget(close);
        messageWidget->setLayout(layout);
        m_layout->addWidget(messageWidget);
        update(); */

    // Animation *animation = new Animation(messageWidget);
    // animation->slideIn();
    // QTimer::singleShot(5000, message, [=] { animation->slideOut(); });
    // startAnimate(this);

    // QObject::connect(close, &QToolButton::clicked, this, [&] { animation->slideOut(); });
    // QObject::connect(animation, &Animation::finished, this,
    //     [&]
    //     {
    //         --m_msgCount;
    //         m_layout->removeWidget(messageWidget);
    //         if (m_msgCount == 0)
    //         {
    //             m_frameAnimation->slideOut();
    //         }
    //         // delete animation;
    //         // delete w;
    //     });

    /*    setMaximumHeight(0);
        m_lastHeight = 0;

        QTimer *timer = new QTimer(this);
        QObject::connect(timer, &QTimer::timeout,
            [=]
            {
                if (m_lastHeight != maximumHeight())
                {
                    int delta = maximumHeight() - m_lastHeight;
                    m_lastHeight = maximumHeight();
                    parentWidget()->resize(parentWidget()->width(), parentWidget()->height() + delta);
                    parentWidget()->move(parentWidget()->pos().x(), parentWidget()->pos().y() - delta);
                }
            });
        timer->start(10); */
}

void SlideFrame::startAnimate(QWidget *w)
{
    Animation *animation = new Animation(w);
    animation->slideIn();
    QTimer::singleShot(5000, w, [=] { animation->slideOut(); });
}

void SlideFrame::error(const QString &msg)
{
    if (s_frame != nullptr)
        s_frame->addMessage(ERROR, msg);
}

void SlideFrame::warning(const QString &msg)
{
    if (s_frame != nullptr)
        s_frame->addMessage(WARNING, msg);
}

void SlideFrame::information(const QString &msg)
{
    if (s_frame != nullptr)
        s_frame->addMessage(INFORMATION, msg);
}

SlideFrame *SlideFrame::frame(QWidget *parent)
{
    if (parent != nullptr)
    {
        if (s_frame != nullptr)
            return s_frame;
        s_frame = new SlideFrame(parent);
        return s_frame;
    }
    return nullptr;
}
