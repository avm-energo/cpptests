/*
 *
 * Copyright (C) 2015  Dimka Novikov, to@dimkanovikov.pro
 * Copyright (C) 2025  AVM-Energo, support@avmenergo.ru
 *
 */

#pragma once

#include "slideframe/frameslideanimator.h"

namespace SA
{
class FrameAnimation : public QObject
{
    Q_OBJECT
public:
    FrameAnimation(QWidget *parent = nullptr);
    void init();
    void slideIn();
    void slideOut();

signals:
    void finished();

private:
    FrameSlideAnimator *m_animator;
    QWidget *m_widget;
};
}
