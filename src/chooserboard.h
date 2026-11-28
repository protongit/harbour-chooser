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

#ifndef CHOOSERBOARD_H
#define CHOOSERBOARD_H

#include <QElapsedTimer>
#include <QQuickPaintedItem>
#include <QTimer>

#include "chooserengine.h"

class QPainter;
class QMouseEvent;
class QTouchEvent;

/*
 * The playing field. It owns the paint loop (a ~60 Hz timer feeding the
 * engine) and translates multi-touch input into finger circles.
 */
class ChooserBoard : public QQuickPaintedItem
{
    Q_OBJECT
    Q_PROPERTY(ChooserEngine *engine READ engine WRITE setEngine NOTIFY engineChanged)

public:
    explicit ChooserBoard(QQuickItem *parent = 0);

    ChooserEngine *engine() const { return m_engine; }
    void setEngine(ChooserEngine *engine);

    void paint(QPainter *painter);

signals:
    void engineChanged();

protected:
    void touchEvent(QTouchEvent *event);
    void mousePressEvent(QMouseEvent *event);
    void mouseMoveEvent(QMouseEvent *event);
    void mouseReleaseEvent(QMouseEvent *event);
    void mouseUngrabEvent();
    void geometryChanged(const QRectF &newGeometry, const QRectF &oldGeometry);

private slots:
    void onTick();
    void onEngineInteractionChanged();

private:
    void updateBaseRadius();
    void drawCircle(QPainter *painter, const ChooserCircle &circle);

    ChooserEngine *m_engine;
    QTimer m_timer;
    QElapsedTimer m_clock;
    int m_mouseId;
};

#endif // CHOOSERBOARD_H
