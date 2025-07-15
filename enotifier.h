#pragma once

#include <QStaticText>
#include <QWidget>

class QLabel;

class ENotifier : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(qreal opacity READ opacity WRITE setOpacity)

public:
    explicit ENotifier(const QString &text, QWidget *parent = nullptr);
    explicit ENotifier(const QString &text, const QFont &font, int milliseconds, QWidget *parent = nullptr);
    virtual ~ENotifier();

public:
    void showImmediatly();
    void run();

    void fadeOut();

    void setOpacity(qreal opacity);
    qreal opacity() const;

public:
    static void showMessage(const QString &message, QWidget *parent);
    static void showMessage(const QString &message, const QFont &font, QWidget *parent);
    static void showMessage(const QString &message, const QFont &font, int milliseconds, QWidget *parent);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QStaticText m_label;
    qreal m_opacity;
    int m_milliseconds;
};
