#pragma once

#include "abstractanimator.h"

class QPropertyAnimation;

class FrameSlideDecorator;
class FrameSlideAnimator : public AbstractAnimator
{
    Q_OBJECT

public:
    explicit FrameSlideAnimator(QWidget *_widgetForSlide);
    void init();
    void setDecorateBackground(bool _decorate);
    int animationDuration() const;
    void animateForward();
    void slideIn();
    void animateBackward();
    void slideOut();

protected:
    bool eventFilter(QObject *_object, QEvent *_event);

private:
    QWidget *m_widget;

private:
    bool m_decorateBackground;
    // FrameSlideDecorator *m_decorator = nullptr;
    QPropertyAnimation *m_animation = nullptr;
};
