/*
 *
 * Copyright (C) 2015  Dimka Novikov, to@dimkanovikov.pro
 * Copyright (C) 2025  AVM-Energo, support@avmenergo.ru
 *
 */

#include "slideframe/frameanimation.h"

#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QToolButton>

using namespace SA;

FrameAnimation::FrameAnimation(QWidget *parent)
{
    m_widget = parent;
    m_animator = new FrameSlideAnimator(parent);
    m_animator->setApplicationSide(SA::BottomSide);
    m_animator->setDecorateBackground(true);
    connect(m_animator, &FrameSlideAnimator::animationFinished, this, &FrameAnimation::finished);
}

void FrameAnimation::init()
{
    m_animator->init();
}

void FrameAnimation::slideIn()
{
    m_animator->animateForward();
}

void FrameAnimation::slideOut()
{
    m_animator->animateBackward();
}
