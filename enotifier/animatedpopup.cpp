#include "animatedpopup.h"

#include <QScreen>

AnimatedPopup::AnimatedPopup(QWidget *parent)
    : QWidget(parent, Qt::ToolTip | Qt::FramelessWindowHint)
    , m_parent(parent)
    , m_isProcessingQueue(false)
{
    setupUI();
    setupAnimations();
    setupConnections();

    // Set window flags and attributes
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setWindowFlags(Qt::ToolTip | Qt::FramelessWindowHint);
    setFocusPolicy(Qt::NoFocus);
}

AnimatedPopup::~AnimatedPopup()
{
    // Clean up any remaining popups
    for (QWidget *popup : m_activePopups)
    {
        delete popup;
    }
    m_activePopups.clear();
}

void AnimatedPopup::setupUI()
{
    // Main widget doesn't need UI elements as it's just a container
    // Individual popups will be created dynamically
    setAttribute(Qt::WA_TranslucentBackground);
    setAttribute(Qt::WA_ShowWithoutActivating);
    setWindowFlags(Qt::ToolTip | Qt::FramelessWindowHint);
}

void AnimatedPopup::setupAnimations()
{
    m_queueTimer = new QTimer(this);
    m_queueTimer->setSingleShot(true);
    connect(m_queueTimer, &QTimer::timeout, this, &AnimatedPopup::processNextPopup);
}

void AnimatedPopup::setupConnections()
{
    // No direct connections needed for this version
}

void AnimatedPopup::showPopup(const QString &message, int showDuration, int animationDuration)
{
    // Add message to queue
    PopupMessage popupMsg = { message, showDuration, animationDuration };
    m_messageQueue.enqueue(popupMsg);

    // If not currently processing queue, start processing
    if (!m_isProcessingQueue)
    {
        processNextPopup();
    }
}

void AnimatedPopup::processNextPopup()
{
    if (m_messageQueue.isEmpty())
    {
        m_isProcessingQueue = false;
        return;
    }

    m_isProcessingQueue = true;
    PopupMessage msg = m_messageQueue.dequeue();

    createPopupWidget(msg.text, msg.showDuration, msg.animationDuration);

    // Schedule next popup processing
    if (!m_messageQueue.isEmpty())
    {
        m_queueTimer->start(100); // Small delay before next popup
    }
}

void AnimatedPopup::createPopupWidget(const QString &message, int showDuration, int animationDuration)
{
    // Create individual popup widget
    QWidget *popup = new QWidget(this, Qt::ToolTip | Qt::FramelessWindowHint);
    popup->setAttribute(Qt::WA_TranslucentBackground);
    popup->setAttribute(Qt::WA_ShowWithoutActivating);
    popup->setWindowFlags(Qt::ToolTip | Qt::FramelessWindowHint);

    // Create label for the message
    QLabel *label = new QLabel(message, popup);
    label->setStyleSheet("background-color: rgba(0, 0, 0, 220);"
                         "color: white;"
                         "padding: 12px 15px;"
                         "border-radius: 8px;"
                         "font-size: 14px;"
                         "font-family: Arial;"
                         "min-width: 150px;"
                         "max-width: 300px;");
    label->setAlignment(Qt::AlignCenter);
    label->setWordWrap(true);

    // Set popup size based on content
    label->adjustSize();
    popup->resize(label->size() + QSize(20, 20));

    // Create layout
    QVBoxLayout *layout = new QVBoxLayout(popup);
    layout->addWidget(label);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Position the popup
    positionPopup(popup, m_activePopups.size());

    // Store reference to active popup
    m_activePopups.append(popup);

    // Show the popup
    popup->show();

    // Animation to slide up
    QRect parentGeometry;
    if (m_parent)
    {
        parentGeometry = m_parent->geometry();
    }
    else
    {
        parentGeometry = QGuiApplication::primaryScreen()->availableGeometry();
    }

    int startx = popup->x();
    int starty = popup->y();

    QRect finalPos(startx, starty - popup->height(), popup->width(), popup->height());

    // Animation
    QPropertyAnimation *showAnimation = new QPropertyAnimation(popup, "pos");
    showAnimation->setDuration(animationDuration);
    showAnimation->setStartValue(QPoint(startx, starty));
    showAnimation->setEndValue(finalPos.topLeft());
    showAnimation->setEasingCurve(QEasingCurve::OutCubic);

    // Start animation
    showAnimation->start();

    // Timer to hide the popup
    QTimer *hideTimer = new QTimer(popup);
    hideTimer->setSingleShot(true);
    connect(hideTimer, &QTimer::timeout, this,
        [this, popup, showAnimation, hideTimer, startx, starty]()
        {
            // Animation to slide down
            QRect parentGeometry;
            if (m_parent)
            {
                parentGeometry = m_parent->geometry();
            }
            else
            {
                parentGeometry = QGuiApplication::primaryScreen()->availableGeometry();
            }

            // int x = parentGeometry.x() + (parentGeometry.width() - popup->width()) / 2;
            // int y = parentGeometry.y() + parentGeometry.height();

            QPropertyAnimation *hideAnimation = new QPropertyAnimation(popup, "pos");
            hideAnimation->setDuration(showAnimation->duration());
            hideAnimation->setStartValue(popup->pos());
            hideAnimation->setEndValue(QPoint(startx, starty));
            hideAnimation->setEasingCurve(QEasingCurve::InCubic);

            connect(hideAnimation, &QPropertyAnimation::finished, this,
                [this, popup, hideTimer, hideAnimation]()
                {
                    cleanupFinishedPopup(popup);
                    delete hideTimer;
                    delete hideAnimation;
                });

            hideAnimation->start();
        });

    hideTimer->start(showDuration);
}

void AnimatedPopup::positionPopup(QWidget *popup, int index)
{
    QRect parentGeometry;
    if (m_parent)
    {
        parentGeometry = m_parent->geometry();
    }
    else
    {
        parentGeometry = QGuiApplication::primaryScreen()->availableGeometry();
    }

    int x = parentGeometry.x() + (parentGeometry.width() - popup->width()) / 2;

    // Position each popup with some offset from the previous one
    // int y = parentGeometry.y() + parentGeometry.height() - (index + 1) * (popup->height() + 10);
    int y = parentGeometry.y() + parentGeometry.height() - (index) * (popup->height() + 10);

    popup->move(x, y);
}

void AnimatedPopup::cleanupFinishedPopup(QWidget *popup)
{
    // Remove from active popups list
    m_activePopups.removeOne(popup);

    // Update positions of remaining popups
    updatePopupPositions();

    // Delete the popup widget
    popup->deleteLater();

    // Check if we need to process next queued message
    if (m_messageQueue.isEmpty())
    {
        m_isProcessingQueue = false;
    }
    else
    {
        m_queueTimer->start(100);
    }
}

void AnimatedPopup::updatePopupPositions()
{
    // Update positions of all active popups
    for (int i = 0; i < m_activePopups.size(); ++i)
    {
        positionPopup(m_activePopups[i], i);
    }
}
