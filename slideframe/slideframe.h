/*
 *
 * Copyright (C) 2015  Dimka Novikov, to@dimkanovikov.pro
 * Copyright (C) 2025  AVM-Energo, support@avmenergo.ru
 *
 */

#pragma once

#include "frameanimation.h"

#include <QFrame>
#include <QMap>
#include <QVBoxLayout>

enum MessageTypes
{
    ERROR,
    WARNING,
    INFORMATION
};
class SlideFrame : public QFrame
{
    Q_OBJECT
public:
    explicit SlideFrame(QWidget *parent = nullptr);

    static SlideFrame *instance();
    static void setInstance(QWidget *parent = nullptr);
    void initParentWidgetInFrameAnimation();
    void addMessage(int msgType, const QString &msg);
    void startAnimate(QWidget *w);

    void error(const QString &msg);
    void warning(const QString &msg);
    void information(const QString &msg);

    static SlideFrame *frame(QWidget *parent);

private:
    static SlideFrame *s_frame;
    FrameAnimation *m_frameAnimation;
    QVBoxLayout *m_layout;
    QMap<int, int> msgStatusMap;
    int m_msgCount;
    int m_lastHeight;
};
