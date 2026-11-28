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

#include "choosersettings.h"

#include <QDir>
#include <QSettings>
#include <QStandardPaths>

namespace {
const char *kMode = "chooser/mode";
const char *kCount = "chooser/count";
const char *kSound = "chooser/soundEnabled";
const char *kVibration = "chooser/vibrationEnabled";
const char *kCircleSize = "chooser/circleSizeFactor";
const char *kSingleDelay = "chooser/singleDelay";
const char *kGroupDelay = "chooser/groupDelay";
const char *kOrderDelay = "chooser/orderDelay";
const char *kClearOnTouch = "chooser/clearOnTouch";
const char *kLifetime = "chooser/circleLifetime";
const char *kGroupLifetime = "chooser/groupCircleLifetime";
const char *kOrderLifetime = "chooser/orderCircleLifetime";
const char *kTutorial = "chooser/hasSeenTutorial";
}

ChooserSettings::ChooserSettings(QObject *parent)
    : QObject(parent)
    , m_settings(0)
    , m_mode(0)
    , m_count(1)
    , m_soundEnabled(true)
    , m_vibrationEnabled(true)
    , m_circleSizeFactor(1.0)
    , m_singleDelay(3000)
    , m_groupDelay(3000)
    , m_orderDelay(3000)
    , m_clearOnTouch(true)
    , m_circleLifetime(1500)
    , m_groupCircleLifetime(1500)
    , m_orderCircleLifetime(2000)
    , m_hasSeenTutorial(false)
{
    load();
}

QString ChooserSettings::settingsPath()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + QStringLiteral("/settings.ini");
}

void ChooserSettings::load()
{
    m_settings = new QSettings(settingsPath(), QSettings::IniFormat, this);

    m_mode = qBound(0, m_settings->value(kMode, 0).toInt(), 2);
    m_count = m_settings->value(kCount, m_mode == 1 ? 2 : 1).toInt();
    m_count = qBound(m_mode == 1 ? 2 : 1, m_count, 5);
    m_soundEnabled = m_settings->value(kSound, true).toBool();
    m_vibrationEnabled = m_settings->value(kVibration, true).toBool();
    m_circleSizeFactor = qBound(qreal(0.5),
                                m_settings->value(kCircleSize, 1.0).toReal(),
                                qreal(2.0));
    m_singleDelay = qBound(500, m_settings->value(kSingleDelay, 3000).toInt(), 15000);
    m_groupDelay = qBound(500, m_settings->value(kGroupDelay, 3000).toInt(), 15000);
    m_orderDelay = qBound(500, m_settings->value(kOrderDelay, 3000).toInt(), 15000);
    m_clearOnTouch = m_settings->value(kClearOnTouch, true).toBool();
    m_circleLifetime = qBound(200, m_settings->value(kLifetime, 1500).toInt(), 10000);
    m_groupCircleLifetime = qBound(200, m_settings->value(kGroupLifetime, 1500).toInt(), 10000);
    m_orderCircleLifetime = qBound(200, m_settings->value(kOrderLifetime, 2000).toInt(), 10000);
    m_hasSeenTutorial = m_settings->value(kTutorial, false).toBool();
}

void ChooserSettings::store()
{
    if (!m_settings)
        return;

    m_settings->setValue(kMode, m_mode);
    m_settings->setValue(kCount, m_count);
    m_settings->setValue(kSound, m_soundEnabled);
    m_settings->setValue(kVibration, m_vibrationEnabled);
    m_settings->setValue(kCircleSize, m_circleSizeFactor);
    m_settings->setValue(kSingleDelay, m_singleDelay);
    m_settings->setValue(kGroupDelay, m_groupDelay);
    m_settings->setValue(kOrderDelay, m_orderDelay);
    m_settings->setValue(kClearOnTouch, m_clearOnTouch);
    m_settings->setValue(kLifetime, m_circleLifetime);
    m_settings->setValue(kGroupLifetime, m_groupCircleLifetime);
    m_settings->setValue(kOrderLifetime, m_orderCircleLifetime);
    m_settings->setValue(kTutorial, m_hasSeenTutorial);
    m_settings->sync();
}

void ChooserSettings::setMode(int mode)
{
    mode = qBound(0, mode, 2);
    if (mode == m_mode)
        return;

    m_mode = mode;
    if (m_mode == 1 && m_count < 2)
        m_count = 2;
    store();
    emit changed();
}

void ChooserSettings::setCount(int count)
{
    count = qBound(m_mode == 1 ? 2 : 1, count, 5);
    if (count == m_count)
        return;

    m_count = count;
    store();
    emit changed();
}

void ChooserSettings::setSoundEnabled(bool enabled)
{
    if (enabled == m_soundEnabled)
        return;
    m_soundEnabled = enabled;
    store();
    emit changed();
}

void ChooserSettings::setVibrationEnabled(bool enabled)
{
    if (enabled == m_vibrationEnabled)
        return;
    m_vibrationEnabled = enabled;
    store();
    emit changed();
}

void ChooserSettings::setCircleSizeFactor(qreal factor)
{
    factor = qBound(qreal(0.5), factor, qreal(2.0));
    if (qFuzzyCompare(factor, m_circleSizeFactor))
        return;
    m_circleSizeFactor = factor;
    store();
    emit changed();
}

void ChooserSettings::setSingleDelay(int ms)
{
    ms = qBound(500, ms, 15000);
    if (ms == m_singleDelay)
        return;
    m_singleDelay = ms;
    store();
    emit changed();
}

void ChooserSettings::setGroupDelay(int ms)
{
    ms = qBound(500, ms, 15000);
    if (ms == m_groupDelay)
        return;
    m_groupDelay = ms;
    store();
    emit changed();
}

void ChooserSettings::setOrderDelay(int ms)
{
    ms = qBound(500, ms, 15000);
    if (ms == m_orderDelay)
        return;
    m_orderDelay = ms;
    store();
    emit changed();
}

void ChooserSettings::setClearOnTouch(bool enabled)
{
    if (enabled == m_clearOnTouch)
        return;
    m_clearOnTouch = enabled;
    store();
    emit changed();
}

void ChooserSettings::setCircleLifetime(int ms)
{
    ms = qBound(200, ms, 10000);
    if (ms == m_circleLifetime)
        return;
    m_circleLifetime = ms;
    store();
    emit changed();
}

void ChooserSettings::setGroupCircleLifetime(int ms)
{
    ms = qBound(200, ms, 10000);
    if (ms == m_groupCircleLifetime)
        return;
    m_groupCircleLifetime = ms;
    store();
    emit changed();
}

void ChooserSettings::setOrderCircleLifetime(int ms)
{
    ms = qBound(200, ms, 10000);
    if (ms == m_orderCircleLifetime)
        return;
    m_orderCircleLifetime = ms;
    store();
    emit changed();
}

void ChooserSettings::setHasSeenTutorial(bool seen)
{
    if (seen == m_hasSeenTutorial)
        return;
    m_hasSeenTutorial = seen;
    store();
    emit changed();
}

void ChooserSettings::cycleMode()
{
    m_mode = (m_mode + 1) % 3;
    m_count = (m_mode == 1) ? 2 : 1;
    store();
    emit changed();
}

void ChooserSettings::cycleCount()
{
    if (m_mode == 0)
        m_count = m_count % 5 + 1;
    else if (m_mode == 1)
        m_count = (m_count - 1) % 4 + 2;
    else
        m_count = 1;

    store();
    emit changed();
}

void ChooserSettings::resetDefaults()
{
    m_mode = 0;
    m_count = 1;
    m_soundEnabled = true;
    m_vibrationEnabled = true;
    m_circleSizeFactor = 1.0;
    m_singleDelay = 3000;
    m_groupDelay = 3000;
    m_orderDelay = 3000;
    m_clearOnTouch = true;
    m_circleLifetime = 1500;
    m_groupCircleLifetime = 1500;
    m_orderCircleLifetime = 2000;

    store();
    emit changed();
}
