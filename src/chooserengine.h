/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 *
 * Copyright (C) 2026
 * Based on Chooser, Copyright (C) 2025 UrAvgCode
 * <https://github.com/UrAvgCode/Chooser>
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 */

#ifndef CHOOSERENGINE_H
#define CHOOSERENGINE_H

#include <QColor>
#include <QObject>
#include <QPointF>
#include <QSizeF>
#include <QVector>

#include <random>

/*
 * One finger on the table. The lifetime and animation rules mirror the
 * Android Canvas implementation: the core grows at 0.6 px/ms, the outer ring
 * rotates slowly and the whole circle breathes by +/- 8 %.
 */
struct ChooserCircle
{
    ChooserCircle()
        : id(-1)
        , baseRadius(0)
        , coreRadius(0)
        , radiusVariance(0)
        , color(Qt::white)
        , targetColor(Qt::white)
        , winner(false)
        , hasFinger(true)
        , isGroup(false)
        , isOrder(false)
        , number(0)
        , startAngle(0)
        , sweepAngle(0)
        , timeMs(0)
        , blend(0)
        , removalCountdown(0)
    {
    }

    int id;
    QPointF pos;
    qreal baseRadius;
    qreal coreRadius;
    qreal radiusVariance;
    QColor color;
    QColor targetColor;
    bool winner;
    bool hasFinger;
    bool isGroup;
    bool isOrder;
    int number;
    qreal startAngle;
    qreal sweepAngle;
    qreal timeMs;
    qreal blend;
    qreal removalCountdown;
};

/* A number that floats up and fades out in order mode. */
struct ChooserNumber
{
    ChooserNumber()
        : number(0)
        , size(0)
        , alpha(255)
        , alphaSpeed(0)
        , timeMs(0)
    {
    }

    QPointF pos;
    QPointF origin;
    QColor color;
    int number;
    qreal size;
    qreal alpha;
    qreal alphaSpeed;
    qreal timeMs;
};

class ChooserEngine : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int mode READ mode WRITE setMode NOTIFY modeChanged)
    Q_PROPERTY(int count READ count WRITE setCount NOTIFY countChanged)
    Q_PROPERTY(bool interactionActive READ interactionActive NOTIFY interactionChanged)
    Q_PROPERTY(bool winnerChosen READ winnerChosen NOTIFY interactionChanged)

public:
    enum Mode {
        SingleMode = 0,
        GroupMode = 1,
        OrderMode = 2
    };
    Q_ENUM(Mode)

    explicit ChooserEngine(QObject *parent = 0);

    int mode() const { return m_mode; }
    void setMode(int mode);

    int count() const { return m_count; }
    void setCount(int count);

    bool interactionActive() const { return m_interactionActive; }
    bool winnerChosen() const { return m_winnerChosen; }

    qreal circleSizeFactor() const { return m_circleSizeFactor; }
    void setCircleSizeFactor(qreal factor);

    qreal baseRadius() const { return m_baseRadius; }
    void setBaseRadius(qreal radius);

    int singleDelay() const { return m_singleDelay; }
    void setSingleDelay(int ms);
    int groupDelay() const { return m_groupDelay; }
    void setGroupDelay(int ms);
    int orderDelay() const { return m_orderDelay; }
    void setOrderDelay(int ms);

    bool clearOnTouch() const { return m_clearOnTouch; }
    void setClearOnTouch(bool enabled);

    int circleLifetime() const { return m_circleLifetime; }
    void setCircleLifetime(int ms);
    int groupCircleLifetime() const { return m_groupCircleLifetime; }
    void setGroupCircleLifetime(int ms);
    int orderCircleLifetime() const { return m_orderCircleLifetime; }
    void setOrderCircleLifetime(int ms);

    void seed(quint32 value);

    void touchDown(int id, const QPointF &pos);
    void touchMove(int id, const QPointF &pos);
    void touchUp(int id);

    /* Advances the simulation. Returns true when something was painted. */
    bool tick(qreal dtMs);

    void reset();

    const QVector<ChooserCircle> &activeCircles() const { return m_active; }
    const QVector<ChooserCircle> &deadCircles() const { return m_dead; }
    const QVector<ChooserNumber> &numbers() const { return m_numbers; }

    QColor backgroundColor() const;
    int activeCount() const { return m_active.size(); }
    int winnerCount() const;

signals:
    void modeChanged();
    void countChanged();
    void interactionChanged();
    void fingerDownSound();
    void fingerUpSound();
    void chosenSound();
    void vibrateRequested(int millis);

private:
    qreal random01();
    int randomInt(int maxExclusive);
    qreal delayForMode() const;
    int lifetimeForMode() const;
    QColor nextColor();
    void generatePalette(int amount);
    QColor averageColor(const QVector<QColor> &colors) const;
    int indexOfActive(int id) const;
    void updateCircle(ChooserCircle &circle, qreal dtMs);
    void trySelect();
    void chooseFinger();
    void chooseGroup();
    void startOrder();
    void chooseNextOrder();
    bool anyPending() const;

    int m_mode;
    int m_count;

    qreal m_circleSizeFactor;
    qreal m_baseRadius;

    int m_singleDelay;
    int m_groupDelay;
    int m_orderDelay;

    bool m_clearOnTouch;
    int m_circleLifetime;
    int m_groupCircleLifetime;
    int m_orderCircleLifetime;

    QVector<ChooserCircle> m_active;
    QVector<ChooserCircle> m_dead;
    QVector<ChooserNumber> m_numbers;
    QVector<QColor> m_palette;

    bool m_interactionActive;
    bool m_winnerChosen;

    bool m_selectPending;
    qreal m_selectCountdown;

    bool m_orderPending;
    qreal m_orderCountdown;
    int m_nextOrderNumber;

    qreal m_resetCountdown;
    QColor m_background;
    qreal m_backgroundFlash;

    std::mt19937 m_rng;
};

#endif // CHOOSERENGINE_H
