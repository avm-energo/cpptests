/*
 *
 * Copyright (C) 2015  Dimka Novikov, to@dimkanovikov.pro
 * Copyright (C) 2025  AVM-Energo, support@avmenergo.ru
 *
 */

#include "slideframe/animation.h"

#include "slideframe/slideanimator.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QToolButton>

Animation::Animation(QWidget *parent)
{
    m_widget = parent;
    m_animator = new SlideAnimator(parent);
    connect(m_animator, &SlideAnimator::animationFinished, this, &Animation::finished);
}

int Animation::slideIn(bool _fixBackground, bool _fixStartSize)
{
    return slide(_fixBackground, _fixStartSize, true);
}

int Animation::slideOut(bool _fixBackground, bool _fixStartSize)
{
    return slide(_fixBackground, _fixStartSize, false);
}

int Animation::slide(bool _fixBackground, bool _fixStartSize, bool _in)
{
    m_animator->setFixBackground(_fixBackground);
    m_animator->setFixStartSize(_fixStartSize);

    return runAnimation(_in);
}

int Animation::runAnimation(bool _in)
{
    if (_in)
    {
        m_animator->animateForward();
    }
    else
    {
        m_animator->animateBackward();
    }

    return m_animator->animationDuration();
}
