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

#include "chooserengine.h"

#include <QDateTime>
#include <QMap>

#include <algorithm>
#include <cmath>

namespace {
const qreal kCoreGrowthPerMs = 0.6;   // px / ms
const qreal kInitialCircle = 50.0;    // fallback radius in px
const qreal kRadiusVariance = 0.08;
}

ChooserEngine::ChooserEngine(QObject *parent)
    : QObject(parent)
    , m_mode(SingleMode)
    , m_count(1)
    , m_circleSizeFactor(1.0)
    , m_baseRadius(kInitialCircle)
    , m_singleDelay(3000)
    , m_groupDelay(3000)
    , m_orderDelay(3000)
    , m_clearOnTouch(true)
    , m_circleLifetime(1500)
    , m_groupCircleLifetime(1500)
    , m_orderCircleLifetime(2000)
    , m_interactionActive(false)
    , m_winnerChosen(false)
    , m_selectPending(false)
    , m_selectCountdown(0)
    , m_orderPending(false)
    , m_orderCountdown(0)
    , m_nextOrderNumber(1)
    , m_resetCountdown(0)
    , m_background(Qt::black)
    , m_backgroundFlash(0)
    , m_rng(static_cast<quint32>(QDateTime::currentMSecsSinceEpoch() & 0xffffffffULL))
{
}

void ChooserEngine::setMode(int mode)
{
    mode = qBound(0, mode, 2);
    if (m_mode == mode)
        return;
    m_mode = mode;
    emit modeChanged();
}

void ChooserEngine::setCount(int count)
{
    const int minimum = m_mode == GroupMode ? 2 : 1;
    count = qBound(minimum, count, 5);
    if (m_count == count)
        return;
    m_count = count;
    emit countChanged();
}

void ChooserEngine::setCircleSizeFactor(qreal factor)
{
    m_circleSizeFactor = qBound(0.5, factor, 2.0);
}

void ChooserEngine::setBaseRadius(qreal radius)
{
    m_baseRadius = qMax(10.0, radius);
}

void ChooserEngine::setSingleDelay(int ms)
{
    m_singleDelay = qBound(500, ms, 15000);
}

void ChooserEngine::setGroupDelay(int ms)
{
    m_groupDelay = qBound(500, ms, 15000);
}

void ChooserEngine::setOrderDelay(int ms)
{
    m_orderDelay = qBound(500, ms, 15000);
}

void ChooserEngine::setClearOnTouch(bool enabled)
{
    m_clearOnTouch = enabled;
}

void ChooserEngine::setCircleLifetime(int ms)
{
    m_circleLifetime = qBound(200, ms, 10000);
}

void ChooserEngine::setGroupCircleLifetime(int ms)
{
    m_groupCircleLifetime = qBound(200, ms, 10000);
}

void ChooserEngine::setOrderCircleLifetime(int ms)
{
    m_orderCircleLifetime = qBound(200, ms, 10000);
}

void ChooserEngine::seed(quint32 value)
{
    m_rng.seed(value);
}

qreal ChooserEngine::random01()
{
    return std::uniform_real_distribution<qreal>(0.0, 1.0)(m_rng);
}

int ChooserEngine::randomInt(int maxExclusive)
{
    if (maxExclusive <= 1)
        return 0;
    return std::uniform_int_distribution<int>(0, maxExclusive - 1)(m_rng);
}

qreal ChooserEngine::delayForMode() const
{
    switch (m_mode) {
    case GroupMode:
        return m_groupDelay;
    case OrderMode:
        return m_orderDelay;
    default:
        return m_singleDelay;
    }
}

int ChooserEngine::lifetimeForMode() const
{
    switch (m_mode) {
    case GroupMode:
        return m_groupCircleLifetime;
    case OrderMode:
        return m_orderCircleLifetime;
    default:
        return m_circleLifetime;
    }
}

void ChooserEngine::generatePalette(int amount)
{
    amount = qMax(1, amount);
    m_palette.clear();

    const qreal hueStep = 1.0 / amount;
    const qreal initialHue = random01() * hueStep;

    for (int i = 0; i < amount; ++i) {
        qreal hue = initialHue + hueStep * i;
        hue -= std::floor(hue);
        const qreal saturation = 0.5 + random01() / 2.0;
        const qreal value = 0.5 + random01() / 2.0;
        m_palette.append(QColor::fromHsvF(hue, saturation, value));
    }

    std::shuffle(m_palette.begin(), m_palette.end(), m_rng);
}

QColor ChooserEngine::nextColor()
{
    if (m_palette.isEmpty())
        generatePalette(5);
    return m_palette.takeFirst();
}

QColor ChooserEngine::averageColor(const QVector<QColor> &colors) const
{
    if (colors.isEmpty())
        return Qt::black;

    int r = 0;
    int g = 0;
    int b = 0;
    for (int i = 0; i < colors.size(); ++i) {
        r += colors.at(i).red();
        g += colors.at(i).green();
        b += colors.at(i).blue();
    }
    const int size = colors.size();
    return QColor(r / size, g / size, b / size);
}

int ChooserEngine::indexOfActive(int id) const
{
    for (int i = 0; i < m_active.size(); ++i) {
        if (m_active.at(i).id == id)
            return i;
    }
    return -1;
}

int ChooserEngine::winnerCount() const
{
    int result = 0;
    for (int i = 0; i < m_active.size(); ++i) {
        if (m_active.at(i).winner)
            ++result;
    }
    for (int i = 0; i < m_dead.size(); ++i) {
        if (m_dead.at(i).winner)
            ++result;
    }
    return result;
}

QColor ChooserEngine::backgroundColor() const
{
    if (m_backgroundFlash <= 0)
        return Qt::black;

    const qreal t = qBound(0.0, m_backgroundFlash, 1.0);
    return QColor(
        qRound(0 * (1.0 - t) + m_background.red() * t),
        qRound(0 * (1.0 - t) + m_background.green() * t),
        qRound(0 * (1.0 - t) + m_background.blue() * t));
}

void ChooserEngine::touchDown(int id, const QPointF &pos)
{
    if (m_winnerChosen) {
        if (!m_clearOnTouch)
            return;
        reset();
    }

    if (m_active.isEmpty()) {
        m_dead.clear();
        m_numbers.clear();
    }

    const int existing = indexOfActive(id);
    if (existing >= 0) {
        m_active[existing].pos = pos;
        m_active[existing].hasFinger = true;
    } else {
        ChooserCircle circle;
        circle.id = id;
        circle.pos = pos;
        circle.baseRadius = m_baseRadius * m_circleSizeFactor;
        circle.radiusVariance = circle.baseRadius * kRadiusVariance;
        circle.isGroup = (m_mode == GroupMode);
        circle.isOrder = (m_mode == OrderMode);
        circle.color = m_mode == GroupMode ? QColor(Qt::white) : nextColor();
        circle.targetColor = circle.color;
        circle.startAngle = random01() * 360.0;
        circle.sweepAngle = random01() * -360.0;
        m_active.append(circle);
    }

    m_selectPending = true;
    m_selectCountdown = delayForMode();
    m_resetCountdown = 0;

    if (!m_interactionActive) {
        m_interactionActive = true;
        emit interactionChanged();
    }

    emit fingerDownSound();
}

void ChooserEngine::touchMove(int id, const QPointF &pos)
{
    const int index = indexOfActive(id);
    if (index >= 0)
        m_active[index].pos = pos;
}

void ChooserEngine::touchUp(int id)
{
    const int index = indexOfActive(id);
    if (index < 0)
        return;

    ChooserCircle circle = m_active.takeAt(index);

    if (m_winnerChosen) {
        if (circle.winner) {
            // Winners stay visible for one lifetime before shrinking away.
            circle.removalCountdown = lifetimeForMode();
        } else {
            circle.hasFinger = false;
        }
    } else {
        circle.hasFinger = false;
        emit fingerUpSound();
    }

    m_dead.append(circle);

    if (m_active.isEmpty()) {
        m_selectPending = false;
        m_orderPending = false;
        if (m_winnerChosen) {
            m_resetCountdown = lifetimeForMode();
        } else {
            // Nobody was picked: bring the top buttons back immediately.
            m_interactionActive = false;
        }
        emit interactionChanged();
    }
}

void ChooserEngine::trySelect()
{
    // The original app never picks a finger if there are not more fingers
    // than the requested number of winners.
    if (m_active.size() <= m_count)
        return;

    m_winnerChosen = true;

    switch (m_mode) {
    case GroupMode:
        chooseGroup();
        break;
    case OrderMode:
        startOrder();
        break;
    default:
        chooseFinger();
        break;
    }

    emit interactionChanged();
}

void ChooserEngine::chooseFinger()
{
    QVector<int> order;
    order.reserve(m_active.size());
    for (int i = 0; i < m_active.size(); ++i)
        order.append(i);
    std::shuffle(order.begin(), order.end(), m_rng);

    QVector<QColor> winnerColors;
    QVector<ChooserCircle> removed;

    for (int i = 0; i < order.size(); ++i) {
        const int index = order.at(i);
        const bool chosen = i >= order.size() - m_count;
        if (chosen) {
            m_active[index].winner = true;
            winnerColors.append(m_active.at(index).color);
        } else {
            removed.append(m_active.at(index));
        }
    }

    // Remove the losers from the active set; they shrink immediately.
    for (int i = m_active.size() - 1; i >= 0; --i) {
        if (!m_active.at(i).winner) {
            ChooserCircle circle = m_active.takeAt(i);
            circle.hasFinger = false;
            m_dead.append(circle);
        }
    }

    m_background = averageColor(winnerColors);
    m_backgroundFlash = 1.0;

    emit chosenSound();
    emit vibrateRequested(100);
    Q_UNUSED(removed);
}

void ChooserEngine::chooseGroup()
{
    QVector<int> order;
    order.reserve(m_active.size());
    for (int i = 0; i < m_active.size(); ++i)
        order.append(i);
    std::shuffle(order.begin(), order.end(), m_rng);

    const int teamSize = order.size() / m_count;
    int remainder = order.size() % m_count;

    generatePalette(m_count);

    int position = 0;
    for (int group = 0; group < m_count; ++group) {
        const int size = (remainder-- > 0) ? teamSize + 1 : teamSize;
        const QColor color = nextColor();
        for (int member = 0; member < size; ++member) {
            ChooserCircle &circle = m_active[order.at(position++)];
            circle.winner = true;
            circle.targetColor = color;
            circle.blend = 0.0;
        }
    }

    emit vibrateRequested(100);
}

void ChooserEngine::startOrder()
{
    m_nextOrderNumber = 1;
    chooseNextOrder();
}

void ChooserEngine::chooseNextOrder()
{
    QVector<int> candidates;
    for (int i = 0; i < m_active.size(); ++i) {
        if (!m_active.at(i).winner && m_active.at(i).isOrder)
            candidates.append(i);
    }

    if (candidates.isEmpty()) {
        m_orderPending = false;
        return;
    }

    const int index = candidates.at(randomInt(candidates.size()));
    ChooserCircle &circle = m_active[index];
    circle.winner = true;
    circle.number = m_nextOrderNumber++;
    circle.coreRadius *= 1.2;

    ChooserNumber floating;
    floating.origin = QPointF(circle.pos.x(), circle.pos.y() - circle.baseRadius);
    floating.pos = floating.origin;
    floating.color = circle.color;
    floating.number = circle.number;
    floating.size = circle.baseRadius;
    m_numbers.append(floating);

    emit fingerUpSound();
    emit vibrateRequested(40);

    m_orderPending = true;
    m_orderCountdown = qMin(3000.0 / qMax(1, m_active.size()), 800.0);
}

void ChooserEngine::updateCircle(ChooserCircle &circle, qreal dtMs)
{
    const qreal target = circle.hasFinger ? circle.baseRadius : 0.0;
    if (circle.coreRadius < target)
        circle.coreRadius = qMin(circle.coreRadius + dtMs * kCoreGrowthPerMs, target);
    else
        circle.coreRadius = qMax(circle.coreRadius - dtMs * kCoreGrowthPerMs, target);

    circle.startAngle = std::fmod(circle.startAngle + dtMs * 0.3, 360.0);
    if (circle.sweepAngle <= 360.0)
        circle.sweepAngle += dtMs * 0.45;

    if (circle.isGroup && circle.blend < 1.0)
        circle.blend = qMin(1.0, circle.blend + dtMs * 0.01);

    circle.timeMs += dtMs;
}

bool ChooserEngine::anyPending() const
{
    return m_selectPending
        || m_orderPending
        || m_resetCountdown > 0
        || m_backgroundFlash > 0;
}

bool ChooserEngine::tick(qreal dtMs)
{
    if (dtMs <= 0)
        dtMs = 1;

    for (int i = 0; i < m_active.size(); ++i)
        updateCircle(m_active[i], dtMs);

    for (int i = 0; i < m_dead.size(); ++i) {
        ChooserCircle &circle = m_dead[i];
        if (circle.removalCountdown > 0) {
            circle.removalCountdown -= dtMs;
            if (circle.removalCountdown <= 0) {
                circle.removalCountdown = 0;
                circle.hasFinger = false;
            }
        }
        updateCircle(circle, dtMs);
    }

    for (int i = m_dead.size() - 1; i >= 0; --i) {
        if (m_dead.at(i).coreRadius <= 0.0)
            m_dead.removeAt(i);
    }

    for (int i = 0; i < m_numbers.size(); ++i) {
        ChooserNumber &number = m_numbers[i];
        number.alphaSpeed += dtMs * 0.00004;
        number.alpha -= number.alphaSpeed * dtMs;
        number.alphaSpeed += dtMs * 0.00004;
        number.alpha = qBound(0.0, number.alpha, 255.0);
        number.pos.setX(number.origin.x()
                        + std::sin(number.timeMs * 0.003) * number.size * 0.25);
        number.pos.setY(number.pos.y() - number.size * dtMs * 0.0005);
        number.timeMs += dtMs;
    }

    for (int i = m_numbers.size() - 1; i >= 0; --i) {
        if (m_numbers.at(i).alpha <= 0)
            m_numbers.removeAt(i);
    }

    if (m_selectPending) {
        m_selectCountdown -= dtMs;
        if (m_selectCountdown <= 0) {
            m_selectPending = false;
            trySelect();
        }
    }

    if (m_orderPending) {
        m_orderCountdown -= dtMs;
        if (m_orderCountdown <= 0) {
            m_orderPending = false;
            chooseNextOrder();
        }
    }

    if (m_resetCountdown > 0) {
        m_resetCountdown -= dtMs;
        if (m_resetCountdown <= 0)
            reset();
    }

    if (m_backgroundFlash > 0) {
        m_backgroundFlash -= dtMs / 900.0;
        if (m_backgroundFlash < 0)
            m_backgroundFlash = 0;
    }

    return !m_active.isEmpty() || !m_dead.isEmpty() || !m_numbers.isEmpty()
        || anyPending();
}

void ChooserEngine::reset()
{
    m_active.clear();
    m_dead.clear();
    m_numbers.clear();
    m_palette.clear();

    m_interactionActive = false;
    m_winnerChosen = false;
    m_selectPending = false;
    m_selectCountdown = 0;
    m_orderPending = false;
    m_orderCountdown = 0;
    m_nextOrderNumber = 1;
    m_resetCountdown = 0;
    m_background = Qt::black;
    m_backgroundFlash = 0;

    emit interactionChanged();
}
