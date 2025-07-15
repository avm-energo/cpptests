/*
 *
 * Copyright (C) 2015  Dimka Novikov, to@dimkanovikov.pro
 * Copyright (C) 2025  AVM-Energo, support@avmenergo.ru
 *
 */

#pragma once

#include "slideanimator.h"

namespace SA
{
class Animation : public QObject
{
    Q_OBJECT
public:
    Animation(QWidget *parent = nullptr);
    int slideIn(bool _fixBackground = true, bool _fixStartSize = false);
    int slideOut(bool _fixBackground = true, bool _fixStartSize = false);
    int slide(bool _fixBackground = true, bool _fixStartSize = false, bool _in = true);

    static void showMessage(QWidget *parent, int msgType, const QString &msg);
    static void error(QWidget *parent, const QString &msg);
    static void warning(QWidget *parent, const QString &msg);
    static void information(QWidget *parent, const QString &msg);

signals:
    void finished();

private:
    int runAnimation(bool _in);
    SlideAnimator *m_animator;
    QWidget *m_widget;
};
}
