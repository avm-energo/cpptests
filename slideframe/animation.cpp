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

using namespace SA;

Animation::Animation(QWidget *parent)
{
    m_widget = parent;
    m_animator = new SlideAnimator(parent);
    connect(m_animator, &SlideAnimator::animationFinished, this, &Animation::finished);
}

int Animation::slideIn(bool _fixBackground, bool _fixStartSize)
{
    const bool IN = true;
    return slide(_fixBackground, _fixStartSize, IN);
}

int Animation::slideOut(bool _fixBackground, bool _fixStartSize)
{
    const bool OUT = false;
    return slide(_fixBackground, _fixStartSize, OUT);
}

int Animation::slide(bool _fixBackground, bool _fixStartSize, bool _in)
{
    m_animator->setAnimationDirection(FromBottomToTop);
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
