/*
 * Copyright (C) 2015-2017 Dimka Novikov, to@dimkanovikov.pro
 *
 * This library is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 3 of the License, or any later version.
 *
 * This library is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * Full license:
 * https://github.com/dimkanovikov/WidgetAnimationFramework/blob/master/LICENSE
 */

#include "frameslideanimator.h"

#include "frameslidedecorator.h"

#include <QEvent>
#include <QPropertyAnimation>
#include <QWidget>

using namespace SA;
using SA::FrameSlideDecorator;

FrameSlideAnimator::FrameSlideAnimator(QWidget *_widgetForSlide)
    : AbstractAnimator(_widgetForSlide)
    , m_decorateBackground(true)
    // , m_decorator(new FrameSlideDecorator(_widgetForSlide->parentWidget()))
    // , m_animation(new QPropertyAnimation(m_decorator, "slidePos"))
    , m_animation(new QPropertyAnimation(_widgetForSlide, "pos", this))
{
    m_widget = _widgetForSlide;
    // connect(m_animation, &QPropertyAnimation::finished,
    //     [=]
    //     {
    //         setAnimationStopped();
    //         if (isAnimationForward())
    //         {
    //             widgetForSlide()->move(m_decorator->slidePos());
    //         }
    //         else
    //         {
    //             m_decorator->hide();
    //         }
    //     });

    // connect(m_decorator, &FrameSlideDecorator::clicked, this, &FrameSlideAnimator::slideOut);
}

void FrameSlideAnimator::init()
{
    Q_ASSERT(m_widget);
    m_widget->parentWidget()->installEventFilter(this);

    // m_animation->setEasingCurve(QEasingCurve::InQuad);
    m_animation->setDuration(3000);

    // m_decorator->hide();
    m_widget->hide();
}

void FrameSlideAnimator::setApplicationSide(SA::ApplicationSide _side)
{
    if (m_side != _side)
    {
        m_side = _side;
    }
}

void FrameSlideAnimator::setDecorateBackground(bool _decorate)
{
    if (m_decorateBackground != _decorate)
    {
        m_decorateBackground = _decorate;
    }
}

int FrameSlideAnimator::animationDuration() const
{
    return m_animation->duration();
}

void FrameSlideAnimator::animateForward()
{
    slideIn();
}

void FrameSlideAnimator::slideIn()
{
    //
    // Прерываем выполнение, если клиент хочет повторить его
    //
    if (isAnimationInProcess() && isAnimationForward())
        return;
    setAnimationForward();

    //
    // Прячем виджет для анимирования
    //
    // m_widget->lower();
    // m_widget->move(-m_widget->width(), -m_widget->height());
    // m_widget->resize(m_widget->sizeHint());

    //
    // Определим самый верхний виджет
    //
    QWidget *topWidget = m_widget->parentWidget();
    while (topWidget->parentWidget() != 0)
    {
        topWidget = topWidget->parentWidget();
    }

    //
    // Определим финальный размер и положение выезжающего виджета
    //
    // TODO: скорректировать размер, если конфликтует с размером приложения
    //
    QSize finalSize = m_widget->size();
    QPoint startPosition, finalPosition;
    switch (m_side)
    {
    case SA::LeftSide:
    {
        finalSize.setHeight(topWidget->height());
        startPosition = QPoint(-finalSize.width(), 0);
        finalPosition = QPoint(0, 0);
        break;
    }

    case SA::TopSide:
    {
        finalSize.setWidth(topWidget->width());
        startPosition = QPoint(0, -finalSize.height());
        finalPosition = QPoint(0, 0);
        break;
    }

    case SA::RightSide:
    {
        finalSize.setHeight(topWidget->height());
        startPosition = QPoint(topWidget->width(), 0);
        finalPosition = QPoint(topWidget->width() - finalSize.width(), 0);
        break;
    }

    case SA::BottomSide:
    {
        finalSize.setWidth(topWidget->width());
        startPosition = QPoint(0, topWidget->height());
        finalPosition = QPoint(0, topWidget->height() - finalSize.height());
        break;
    }
    }

    //
    // Позиционируем декоратор
    //
    // if (m_decorateBackground)
    // {
    //     m_decorator->setParent(topWidget);
    //     m_decorator->move(0, 0);
    //     m_decorator->grabParent();
    //     m_decorator->show();
    //     m_decorator->raise();
    // }

    //
    // Позиционируем виджет для анимации в исходное положение и настраиваем его
    // размер
    //
    m_widget->move(startPosition);
    m_widget->resize(finalSize);
    m_widget->raise();
    m_widget->show();

    //
    // Сохраним изображение выкатываемого виджета в декораторе
    //
    // m_decorator->grabSlideWidget(m_widget);

    //
    // Выкатываем виджет
    //
    if (m_animation->state() == QPropertyAnimation::Running)
    {
        //
        // ... если ещё не закончилась предыдущая анимация реверсируем её
        //
        m_animation->pause();
        m_animation->setDirection(QPropertyAnimation::Backward);
        m_animation->resume();
    }
    else
    {
        //
        // ... если предыдущая анимация закончилась, запускаем новую анимацию
        //
        // m_animation->setEasingCurve(QEasingCurve::OutQuart);
        m_animation->setDuration(3000);
        m_animation->setDirection(QPropertyAnimation::Forward);
        m_animation->setStartValue(startPosition);
        m_animation->setEndValue(finalPosition);
        m_animation->start();
    }

    //
    // Декорируем фон
    //
    // if (m_decorateBackground)
    // {
    //     const bool DARKER = true;
    //     m_decorator->decorate(DARKER);
    // }
}

void FrameSlideAnimator::animateBackward()
{
    slideOut();
}

void FrameSlideAnimator::slideOut()
{
    //
    // Прерываем выполнение, если клиент хочет повторить его
    //
    if (isAnimationInProcess() && isAnimationBackward())
        return;
    setAnimationBackward();

    if (m_widget->isVisible())
    {
        //
        // Определим самый верхний виджет
        //
        QWidget *topWidget = m_widget->parentWidget();
        while (topWidget->parentWidget() != 0)
        {
            topWidget = topWidget->parentWidget();
        }

        //
        // Прячем анимируемый виджет
        //
        // m_widget->hide();

        //
        // Определяем позиции прокатывания
        //
        const QSize finalSize = m_widget->size();
        QPoint startPosition;
        QPoint finalPosition;
        switch (m_side)
        {
        case SA::LeftSide:
        {
            startPosition = QPoint(0, 0);
            finalPosition = QPoint(-finalSize.width(), 0);
            break;
        }

        case SA::TopSide:
        {
            startPosition = QPoint(0, 0);
            finalPosition = QPoint(0, -finalSize.height());
            break;
        }

        case SA::RightSide:
        {
            startPosition = QPoint(topWidget->width() - finalSize.width(), 0);
            finalPosition = QPoint(topWidget->width(), 0);
            break;
        }

        case SA::BottomSide:
        {
            startPosition = QPoint(0, topWidget->height() - finalSize.height());
            finalPosition = QPoint(0, topWidget->height());
            break;
        }
        }

        //
        // Анимируем закатывание виджета
        //
        if (m_animation->state() == QPropertyAnimation::Running)
        {
            //
            // ... если ещё не закончилась предыдущая анимация реверсируем её
            //
            m_animation->pause();
            m_animation->setDirection(QPropertyAnimation::Backward);
            m_animation->resume();
        }
        else
        {
            //
            // ... если предыдущая анимация закончилась, запускаем новую анимацию
            //
            m_animation->setEasingCurve(QEasingCurve::InQuart);
            m_animation->setDirection(QPropertyAnimation::Forward);
            m_animation->setStartValue(startPosition);
            m_animation->setEndValue(finalPosition);
            m_animation->start();
        }

        //
        // Декорируем фон
        //
        // if (m_decorateBackground)
        // {
        //     const bool LIGHTER = false;
        //     m_decorator->decorate(LIGHTER);
        // }
    }
}

bool FrameSlideAnimator::eventFilter(QObject *_object, QEvent *_event)
{
    /*    if (_object == m_widget->parentWidget() && _event->type() == QEvent::Resize)
        {
            QWidget *widgetForSlideParent = m_widget->parentWidget();
            switch (m_side)
            {
            case SA::RightSide:
            {
                m_widget->move(widgetForSlideParent->width() - m_widget->width(), 0);
                //
                // проваливаемся, для корректировки высоты
                //
            }
            case SA::LeftSide:
            {
                m_widget->resize(m_widget->width(), widgetForSlideParent->height());
                break;
            }

            case SA::BottomSide:
            {
                m_widget->move(0, widgetForSlideParent->height() - m_widget->height());
                //
                // Проваливаемся, для корректировки ширины
                //
            }
            case SA::TopSide:
            {
                m_widget->resize(widgetForSlideParent->width(), m_widget->height());
                break;
            }
            }

            //
            // Сохраним картинку изменённого выкатываемого виджета
            //
            // m_decorator->grabSlideWidget(m_widget);

    #if defined(Q_OS_ANDROID) || defined(Q_OS_IOS)
            //
            // В андройде нужно перерисовать фоновое изображение
            //
            m_decorator->hide();
            m_decorator->grabParent();
            m_decorator->show();
    #endif
        }
    */
    return QObject::eventFilter(_object, _event);
}
