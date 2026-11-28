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

#ifndef CHOOSERFEEDBACK_H
#define CHOOSERFEEDBACK_H

#include <QObject>

class QSoundEffect;
class QFeedbackHapticsEffect;

/*
 * Sound and vibration, mapped from the three events of the original app:
 * finger down, finger up and winner chosen.
 */
class ChooserFeedback : public QObject
{
    Q_OBJECT

public:
    explicit ChooserFeedback(QObject *parent = 0);
    ~ChooserFeedback();

    Q_INVOKABLE void playFingerDown();
    Q_INVOKABLE void playFingerUp();
    Q_INVOKABLE void playFingerChosen();
    Q_INVOKABLE void vibrate(int millis);

public slots:
    void setSoundEnabled(bool enabled);
    void setVibrationEnabled(bool enabled);

private:
    QString soundPath(const QString &name) const;
    void play(QSoundEffect *effect);

    QSoundEffect *m_fingerDown;
    QSoundEffect *m_fingerUp;
    QSoundEffect *m_fingerChosen;
    QFeedbackHapticsEffect *m_haptics;

    bool m_soundEnabled;
    bool m_vibrationEnabled;
};

#endif // CHOOSERFEEDBACK_H
