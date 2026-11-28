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
#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusMessage>
#include <QDBusMetaType>
#include <QDBusVariant>
#include <QDebug>
#include <QDir>
#include <QFileInfo>
#include <QSoundEffect>
#include <QUrl>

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

/*
 * ngfd (the platform feedback daemon) exposes Play(event, a(sv)) on the
 * system bus. Sailjail's Base permission already allows talking to it, so
 * this avoids the extra QtFeedback dependency that Harbour does not accept.
 */
struct NgfProperty
{
    QString name;
    QDBusVariant value;
};

Q_DECLARE_METATYPE(NgfProperty)

QDBusArgument &operator<<(QDBusArgument &argument, const NgfProperty &property)
{
    argument.beginStructure();
    argument << property.name << property.value;
    argument.endStructure();
    return argument;
}

const QDBusArgument &operator>>(const QDBusArgument &argument, NgfProperty &property)
{
    argument.beginStructure();
    argument >> property.name >> property.value;
    argument.endStructure();
    return argument;
}

typedef QList<NgfProperty> NgfPropertyList;
Q_DECLARE_METATYPE(NgfPropertyList)

namespace {

const char *kNgfService = "com.nokia.NonGraphicFeedback1.Backend";
const char *kNgfPath = "/com/nokia/NonGraphicFeedback1";
const char *kNgfInterface = "com.nokia.NonGraphicFeedback1";

void playNgfEvent(const QString &event)
{
    QDBusMessage message = QDBusMessage::createMethodCall(
        QString::fromLatin1(kNgfService),
        QString::fromLatin1(kNgfPath),
        QString::fromLatin1(kNgfInterface),
        QStringLiteral("Play"));
    message << event << QVariant::fromValue(NgfPropertyList());

    const QDBusMessage reply = QDBusConnection::systemBus().call(message,
                                                                 QDBus::Block,
                                                                 500);
    if (reply.type() == QDBusMessage::ErrorMessage) {
        qWarning() << "Chooser: ngfd event failed:" << event << reply.errorMessage();
    } else {
        qDebug() << "Chooser: ngfd" << event
                 << "event id" << reply.arguments().value(0).toUInt();
    }
}

} // namespace

ChooserFeedback::ChooserFeedback(QObject *parent)
    : QObject(parent)
    , m_fingerDown(new QSoundEffect(this))
    , m_fingerUp(new QSoundEffect(this))
    , m_fingerChosen(new QSoundEffect(this))
    , m_soundEnabled(true)
    , m_vibrationEnabled(true)
{
    qDBusRegisterMetaType<NgfProperty>();
    qDBusRegisterMetaType<NgfPropertyList>();

    m_fingerDown->setSource(QUrl::fromLocalFile(soundPath(QStringLiteral("finger_down.wav"))));
    m_fingerUp->setSource(QUrl::fromLocalFile(soundPath(QStringLiteral("finger_up.wav"))));
    m_fingerChosen->setSource(QUrl::fromLocalFile(soundPath(QStringLiteral("finger_chosen.wav"))));

    m_fingerDown->setVolume(0.9);
    m_fingerUp->setVolume(0.9);
    m_fingerChosen->setVolume(0.9);

    QObject::connect(m_fingerDown, &QSoundEffect::statusChanged, this, [this]() {
        qDebug() << "Chooser: sound finger_down status" << m_fingerDown->status();
    });
    QObject::connect(m_fingerUp, &QSoundEffect::statusChanged, this, [this]() {
        qDebug() << "Chooser: sound finger_up status" << m_fingerUp->status();
    });
    QObject::connect(m_fingerChosen, &QSoundEffect::statusChanged, this, [this]() {
        qDebug() << "Chooser: sound finger_chosen status" << m_fingerChosen->status();
    });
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

    // Long pulses use the "notice" effect, the short order ticks use the
    // light touch effect. Both are haptic-only profiles shipped with ngfd.
    playNgfEvent(millis >= 80 ? QStringLiteral("vibra")
                              : QStringLiteral("feedback_press"));
}
