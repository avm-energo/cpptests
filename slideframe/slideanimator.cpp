/*
 *
 * Copyright (C) 2015  Dimka Novikov, to@dimkanovikov.pro
 * Copyright (C) 2025  AVM-Energo, support@avmenergo.ru
 *
 */

#include "slideframe/slideanimator.h"

#include <QEvent>
#include <QPropertyAnimation>
#include <QWidget>

SlideAnimator::SlideAnimator(QWidget *_widgetForSlide)
    : AbstractAnimator(_widgetForSlide)
    , m_isFixBackground(true)
    , m_isFixStartSize(false)
    , m_animation(new QPropertyAnimation(_widgetForSlide, "maximumHeight"))
    , m_decorator(new SlideForegroundDecorator(_widgetForSlide))
{
    Q_ASSERT(_widgetForSlide);

    _widgetForSlide->installEventFilter(this);
    m_animation->setDuration(1500);
    m_decorator->hide();

    //
    // Синхронизируем изменение минимальных границ с максимальными
    //
    connect(m_animation, &QPropertyAnimation::valueChanged,
        [=] { widgetForSlide()->setMinimumHeight(widgetForSlide()->maximumHeight()); });

    //
    // Корректировки размера по завершению
    //
    connect(m_animation, &QPropertyAnimation::finished,
        [=]
        {
            setAnimationStopped();
            m_decorator->hide();
        });
}

void SlideAnimator::setFixBackground(bool _fix)
{
    m_isFixBackground = _fix;
}

void SlideAnimator::setFixStartSize(bool _fix)
{
    m_isFixStartSize = _fix;
}

int SlideAnimator::animationDuration() const
{
    return m_animation->duration();
}

void SlideAnimator::animateForward()
{
    slideIn();
}

void SlideAnimator::slideIn()
{
    if (!m_startMinSize.isValid())
    {
        m_startMinSize = widgetForSlide()->minimumSize();
    }
    if (!m_startMaxSize.isValid())
    {
        m_startMaxSize = widgetForSlide()->maximumSize();
    }
    if (!m_startSize.isValid())
    {
        m_startSize = widgetForSlide()->sizeHint();
    }

    //
    // Прерываем выполнение, если клиент хочет повторить его
    //
    if (isAnimationInProcess() && isAnimationForward())
        return;
    setAnimationForward();

    //
    // Определим размер неизменяемой стороны выкатываемого виджета
    //
    widgetForSlide()->setMaximumHeight(0);
    widgetForSlide()->show();
    const QSize currentSize = widgetForSlide()->size();

    //
    // Определим финальный размер выкатываемого виджета
    //
    QSize finalSize = currentSize;
    fixSize(m_startSize, finalSize);

    //
    // Сформируем изображение выкатываемого виджета
    //
    // NOTE: т.к. у виджета меняется свойство maximumSize, его невозможно
    // корректно отрисовать,
    //		 если высота или ширина равны нулю, поэтому применяем небольшую
    // хитрость
    //
    widgetForSlide()->hide();
    fixSizeOfWidgetForSlide(finalSize);
    m_decorator->grabParent(finalSize);
    fixSizeOfWidgetForSlide(currentSize);
    widgetForSlide()->show();

    if (m_isFixBackground)
    {
        //
        // Позиционируем декоратор
        //
        m_decorator->move(0, 0);
        m_decorator->show();
        m_decorator->raise();
    }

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
        m_animation->setEasingCurve(QEasingCurve::OutQuart);
        m_animation->setDirection(QPropertyAnimation::Forward);
        m_animation->setStartValue(widgetForSlide()->height());
        m_animation->setEndValue(finalSize.height());
        m_animation->start();
    }
}

void SlideAnimator::animateBackward()
{
    slideOut();
}

void SlideAnimator::slideOut()
{
    if (!m_startMinSize.isValid())
    {
        m_startMinSize = widgetForSlide()->minimumSize();
    }
    if (!m_startMaxSize.isValid())
    {
        m_startMaxSize = widgetForSlide()->maximumSize();
    }
    if (!m_startSize.isValid() || !m_isFixStartSize)
    {
        m_startSize = widgetForSlide()->size();
    }

    //
    // Прерываем выполнение, если клиент хочет повторить его
    //
    if (isAnimationInProcess() && isAnimationBackward())
        return;
    setAnimationBackward();

    //
    // Определяем результирующий размер
    //
    QSize finalSize = widgetForSlide()->size();
    finalSize.setHeight(0);

    //
    // Сформируем изображение выкатываемого виджета
    //
    m_decorator->grabParent(widgetForSlide()->size());

    if (m_isFixBackground)
    {
        //
        // Позиционируем декоратор
        //
        m_decorator->move(0, 0);
        m_decorator->show();
        m_decorator->raise();
    }

    //
    // Закатываем виджет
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
        m_animation->setStartValue(widgetForSlide()->height());
        m_animation->setEndValue(finalSize.height());
        m_animation->start();
        connect(m_animation, &QPropertyAnimation::finished, this, &SlideAnimator::animationFinished);
    }
}

bool SlideAnimator::eventFilter(QObject *_object, QEvent *_event)
{
    if (_object == widgetForSlide() && _event->type() == QEvent::Resize && m_decorator->isVisible())
    {
        //
        // Ничего не делает, позиционирование в точке (0, 0) делает всю работу
        //
    }

    return QObject::eventFilter(_object, _event);
}

void SlideAnimator::fixSize(const QSize &_sourceSize, QSize &_targetSize) const
{
    _targetSize.setHeight(_sourceSize.height());
}

void SlideAnimator::fixSizeOfWidgetForSlide(const QSize &_sourceSize) const
{
    widgetForSlide()->setFixedHeight(_sourceSize.height());
}

QWidget *SlideAnimator::widgetForSlide() const
{
    return qobject_cast<QWidget *>(parent());
}
