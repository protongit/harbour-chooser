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

#include "chooserboard.h"

#include <QColor>
#include <QFont>
#include <QFontMetricsF>
#include <QMouseEvent>
#include <QPainter>
#include <QPen>
#include <QQuickWindow>
#include <QScreen>
#include <QTouchEvent>

#include <cmath>

namespace {

const int kMouseId = 0x7fffff00;

QColor blendColor(const QColor &from, const QColor &to, qreal t)
{
    if (t <= 0.0)
        return from;
    if (t >= 1.0)
        return to;

    return QColor(
        qRound(from.red() * (1.0 - t) + to.red() * t),
        qRound(from.green() * (1.0 - t) + to.green() * t),
        qRound(from.blue() * (1.0 - t) + to.blue() * t),
        qRound(from.alpha() * (1.0 - t) + to.alpha() * t));
}

QColor numberColor(const QColor &base)
{
    qreal hue = base.hsvHueF();
    if (hue < 0.0)
        hue = 0.0;
    return QColor::fromHsvF(hue, 0.2, 1.0);
}

} // namespace

ChooserBoard::ChooserBoard(QQuickItem *parent)
    : QQuickPaintedItem(parent)
    , m_engine(0)
    , m_mouseId(-1)
{
    setAntialiasing(true);
    setAcceptedMouseButtons(Qt::LeftButton);
    setOpaquePainting(true);

    m_clock.start();
    m_timer.setInterval(16);
    m_timer.setTimerType(Qt::PreciseTimer);
    connect(&m_timer, &QTimer::timeout, this, &ChooserBoard::onTick);
    m_timer.start();
}

void ChooserBoard::setEngine(ChooserEngine *engine)
{
    if (m_engine == engine)
        return;

    if (m_engine)
        disconnect(m_engine, 0, this, 0);

    m_engine = engine;

    if (m_engine) {
        connect(m_engine, &ChooserEngine::interactionChanged,
                this, &ChooserBoard::onEngineInteractionChanged);
        connect(m_engine, &ChooserEngine::modeChanged,
                this, &ChooserBoard::onEngineInteractionChanged);
        connect(m_engine, &ChooserEngine::countChanged,
                this, &ChooserBoard::onEngineInteractionChanged);
    }

    updateBaseRadius();
    emit engineChanged();
    update();
}

void ChooserBoard::onEngineInteractionChanged()
{
    update();
}

void ChooserBoard::onTick()
{
    const qint64 elapsed = m_clock.restart();
    if (!m_engine)
        return;

    // Do not animate while the app is covered, locked or suspended.
    if (!isVisible() || !window() || !window()->isExposed())
        return;

    qreal dt = static_cast<qreal>(elapsed);
    if (dt < 1.0)
        dt = 1.0;
    if (dt > 50.0)
        dt = 50.0;

    if (m_engine->tick(dt))
        update();
}

void ChooserBoard::geometryChanged(const QRectF &newGeometry, const QRectF &oldGeometry)
{
    QQuickPaintedItem::geometryChanged(newGeometry, oldGeometry);
    Q_UNUSED(oldGeometry);
    updateBaseRadius();
}

void ChooserBoard::updateBaseRadius()
{
    if (!m_engine)
        return;

    const qreal shortest = qMin(width(), height());
    if (shortest <= 0)
        return;

    // 50 dp on a typical 360 dp wide phone is about 12 % of the width.
    m_engine->setBaseRadius(shortest * 0.12);
}

void ChooserBoard::touchEvent(QTouchEvent *event)
{
    if (!m_engine) {
        event->ignore();
        return;
    }

    const QList<QTouchEvent::TouchPoint> points = event->touchPoints();
    for (int i = 0; i < points.size(); ++i) {
        const QTouchEvent::TouchPoint &point = points.at(i);
        switch (point.state()) {
        case Qt::TouchPointPressed:
            m_engine->touchDown(point.id(), point.pos());
            break;
        case Qt::TouchPointMoved:
            m_engine->touchMove(point.id(), point.pos());
            break;
        case Qt::TouchPointReleased:
            m_engine->touchUp(point.id());
            break;
        default:
            break;
        }
    }

    event->accept();
    update();
}

void ChooserBoard::mousePressEvent(QMouseEvent *event)
{
    if (!m_engine || event->button() != Qt::LeftButton) {
        event->ignore();
        return;
    }

    m_mouseId = kMouseId;
    m_engine->touchDown(m_mouseId, event->localPos());
    event->accept();
    update();
}

void ChooserBoard::mouseMoveEvent(QMouseEvent *event)
{
    if (!m_engine || m_mouseId < 0) {
        event->ignore();
        return;
    }

    m_engine->touchMove(m_mouseId, event->localPos());
    event->accept();
    update();
}

void ChooserBoard::mouseReleaseEvent(QMouseEvent *event)
{
    if (!m_engine || m_mouseId < 0) {
        event->ignore();
        return;
    }

    m_engine->touchUp(m_mouseId);
    m_mouseId = -1;
    event->accept();
    update();
}

void ChooserBoard::mouseUngrabEvent()
{
    if (m_engine && m_mouseId >= 0) {
        m_engine->touchUp(m_mouseId);
        m_mouseId = -1;
        update();
    }
}

void ChooserBoard::paint(QPainter *painter)
{
    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setRenderHint(QPainter::TextAntialiasing, true);

    if (!m_engine) {
        painter->fillRect(boundingRect(), Qt::black);
        return;
    }

    painter->fillRect(boundingRect(), m_engine->backgroundColor());

    // Active circles first, then the shrinking ones (same order as the
    // original Canvas implementation).
    const QVector<ChooserCircle> &active = m_engine->activeCircles();
    for (int i = 0; i < active.size(); ++i)
        drawCircle(painter, active.at(i));

    const QVector<ChooserCircle> &dead = m_engine->deadCircles();
    for (int i = 0; i < dead.size(); ++i)
        drawCircle(painter, dead.at(i));

    const QVector<ChooserNumber> &numbers = m_engine->numbers();
    for (int i = 0; i < numbers.size(); ++i) {
        const ChooserNumber &number = numbers.at(i);
        if (number.alpha <= 0)
            continue;

        QFont font = painter->font();
        font.setPixelSize(qMax(1, qRound(number.size)));
        painter->setFont(font);

        const QFontMetricsF metrics(font);
        const qreal baseline = number.pos.y()
            + (metrics.ascent() - metrics.descent()) / 2.0;

        QColor color = number.color;
        color.setAlpha(qRound(number.alpha));
        painter->setPen(color);
        painter->drawText(QPointF(number.pos.x(), baseline),
                          QString::number(number.number));
    }
}

void ChooserBoard::drawCircle(QPainter *painter, const ChooserCircle &circle)
{
    const qreal radius = circle.coreRadius
        + circle.radiusVariance * std::sin(circle.timeMs * 0.006);
    if (radius <= 0.5)
        return;

    const qreal innerRadius = radius * 0.6;
    const qreal strokeWidth = radius * 0.19;
    if (strokeWidth <= 0.0)
        return;

    QColor color = circle.color;
    if (circle.isGroup) {
        color = blendColor(QColor(Qt::white), circle.targetColor,
                           qBound(qreal(0.0), circle.blend, qreal(1.0)));
    }
    if (circle.isOrder && circle.coreRadius > circle.baseRadius)
        color = blendColor(color, QColor(Qt::white), 0.5);

    QColor lightColor(255, 255, 255, 65);
    if (circle.isGroup) {
        lightColor = blendColor(QColor(180, 180, 180),
                                QColor(255, 255, 255, 65),
                                qBound(qreal(0.0), circle.blend, qreal(1.0)));
    }

    const QRectF centerRect(circle.pos.x() - innerRadius,
                            circle.pos.y() - innerRadius,
                            innerRadius * 2.0, innerRadius * 2.0);
    const QRectF ringRect(circle.pos.x() - radius,
                          circle.pos.y() - radius,
                          radius * 2.0, radius * 2.0);

    QPen pen(color, strokeWidth, Qt::SolidLine, Qt::RoundCap);
    painter->setPen(pen);
    painter->setBrush(color);
    painter->drawEllipse(centerRect);

    painter->setBrush(Qt::NoBrush);
    painter->drawArc(ringRect,
                     qRound(-circle.startAngle * 16.0),
                     qRound(-circle.sweepAngle * 16.0));

    painter->setPen(QPen(lightColor, strokeWidth, Qt::SolidLine, Qt::RoundCap));
    painter->drawArc(centerRect,
                     qRound(-(circle.startAngle + 180.0) * 16.0),
                     qRound(-(circle.sweepAngle / 2.0) * 16.0));
    painter->drawArc(ringRect,
                     qRound(-circle.startAngle * 16.0),
                     qRound(-(circle.sweepAngle / 2.0) * 16.0));

    if (circle.isOrder && circle.number > 0) {
        const qreal textSize = circle.coreRadius
            + circle.radiusVariance * std::sin(circle.timeMs * 0.006);

        QFont font = painter->font();
        font.setPixelSize(qMax(1, qRound(textSize)));
        painter->setFont(font);

        const QFontMetricsF metrics(font);
        const qreal baseline = circle.pos.y()
            + (metrics.ascent() - metrics.descent()) / 2.0;
        const qreal shadow = textSize * 0.04;

        painter->setPen(QColor(0, 0, 0, 80));
        painter->drawText(QPointF(circle.pos.x() + shadow, baseline + shadow),
                          QString::number(circle.number));

        painter->setPen(numberColor(circle.color));
        painter->drawText(QPointF(circle.pos.x(), baseline),
                          QString::number(circle.number));
    }

    painter->setBrush(Qt::NoBrush);
}
