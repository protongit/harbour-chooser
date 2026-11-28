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

#include "chooserfeedback.h"

#include <QCoreApplication>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QSoundEffect>
#include <QUrl>

#include <QtFeedback/QFeedbackHapticsEffect>

namespace {

QString soundDirectory()
{
    const QByteArray overrideDir = qgetenv("CHOOSER_SOUND_DIR");
    if (!overrideDir.isEmpty())
        return QString::fromLocal8Bit(overrideDir);

    const QString installed = QCoreApplication::applicationDirPath()
        + QStringLiteral("/../share/harbour-chooser/sounds");
    if (QFileInfo(installed).isDir())
        return QDir(installed).canonicalPath();

    const QString system = QStringLiteral("/usr/share/harbour-chooser/sounds");
    if (QFileInfo(system).isDir())
        return system;

    return QDir(installed).canonicalPath();
}

} // namespace

ChooserFeedback::ChooserFeedback(QObject *parent)
    : QObject(parent)
    , m_fingerDown(new QSoundEffect(this))
    , m_fingerUp(new QSoundEffect(this))
    , m_fingerChosen(new QSoundEffect(this))
    , m_haptics(new QFeedbackHapticsEffect(this))
    , m_soundEnabled(true)
    , m_vibrationEnabled(true)
{
    m_fingerDown->setSource(QUrl::fromLocalFile(soundPath(QStringLiteral("finger_down.wav"))));
    m_fingerUp->setSource(QUrl::fromLocalFile(soundPath(QStringLiteral("finger_up.wav"))));
    m_fingerChosen->setSource(QUrl::fromLocalFile(soundPath(QStringLiteral("finger_chosen.wav"))));

    m_fingerDown->setVolume(0.9);
    m_fingerUp->setVolume(0.9);
    m_fingerChosen->setVolume(0.9);

    m_haptics->setDuration(100);
    m_haptics->setIntensity(1.0);
    m_haptics->setAttackTime(0);
    m_haptics->setFadeTime(0);
}

ChooserFeedback::~ChooserFeedback()
{
}

QString ChooserFeedback::soundPath(const QString &name) const
{
    const QString path = soundDirectory() + QLatin1Char('/') + name;
    if (!QFileInfo(path).isFile())
        qWarning() << "Chooser: sound file missing:" << path;
    return path;
}

void ChooserFeedback::setSoundEnabled(bool enabled)
{
    m_soundEnabled = enabled;
}

void ChooserFeedback::setVibrationEnabled(bool enabled)
{
    m_vibrationEnabled = enabled;
}

void ChooserFeedback::play(QSoundEffect *effect)
{
    if (!m_soundEnabled)
        return;

    effect->stop();
    effect->play();
}

void ChooserFeedback::playFingerDown()
{
    play(m_fingerDown);
}

void ChooserFeedback::playFingerUp()
{
    play(m_fingerUp);
}

void ChooserFeedback::playFingerChosen()
{
    play(m_fingerChosen);
}

void ChooserFeedback::vibrate(int millis)
{
    if (!m_vibrationEnabled || millis <= 0)
        return;

    m_haptics->stop();
    m_haptics->setDuration(millis);
    m_haptics->start();
}
