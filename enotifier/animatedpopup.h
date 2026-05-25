#include <QApplication>
#include <QLabel>
#include <QList>
#include <QPropertyAnimation>
#include <QQueue>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

class AnimatedPopup : public QWidget
{

public:
    explicit AnimatedPopup(QWidget *parent = nullptr);
    ~AnimatedPopup();

    void showPopup(const QString &message, int showDuration = 2000, int animationDuration = 500);

private:
    struct PopupMessage
    {
        QString text;
        int showDuration;
        int animationDuration;
    };

    QWidget *m_parent;
    QList<QWidget *> m_activePopups;
    QQueue<PopupMessage> m_messageQueue;
    QTimer *m_queueTimer;
    bool m_isProcessingQueue;

    void setupUI();
    void setupAnimations();
    void setupConnections();
    void processNextPopup();
    void createPopupWidget(const QString &message, int showDuration, int animationDuration);
    void positionPopup(QWidget *popup, int index);
    void cleanupFinishedPopup(QWidget *popup);
    void updatePopupPositions();
};
