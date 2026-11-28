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

#ifndef CHOOSERSETTINGS_H
#define CHOOSERSETTINGS_H

#include <QObject>
#include <QString>

class QSettings;

/*
 * Persisted preferences. QSettings is pointed at an explicit file inside
 * QStandardPaths::AppDataLocation: sailjail whitelists that directory, while
 * the default ~/.config/<org>/<app>.conf is not writable in the sandbox.
 */
class ChooserSettings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int mode READ mode WRITE setMode NOTIFY changed)
    Q_PROPERTY(int count READ count WRITE setCount NOTIFY changed)
    Q_PROPERTY(bool soundEnabled READ soundEnabled WRITE setSoundEnabled NOTIFY changed)
    Q_PROPERTY(bool vibrationEnabled READ vibrationEnabled WRITE setVibrationEnabled NOTIFY changed)
    Q_PROPERTY(qreal circleSizeFactor READ circleSizeFactor WRITE setCircleSizeFactor NOTIFY changed)
    Q_PROPERTY(int singleDelay READ singleDelay WRITE setSingleDelay NOTIFY changed)
    Q_PROPERTY(int groupDelay READ groupDelay WRITE setGroupDelay NOTIFY changed)
    Q_PROPERTY(int orderDelay READ orderDelay WRITE setOrderDelay NOTIFY changed)
    Q_PROPERTY(bool clearOnTouch READ clearOnTouch WRITE setClearOnTouch NOTIFY changed)
    Q_PROPERTY(int circleLifetime READ circleLifetime WRITE setCircleLifetime NOTIFY changed)
    Q_PROPERTY(int groupCircleLifetime READ groupCircleLifetime WRITE setGroupCircleLifetime NOTIFY changed)
    Q_PROPERTY(int orderCircleLifetime READ orderCircleLifetime WRITE setOrderCircleLifetime NOTIFY changed)
    Q_PROPERTY(bool hasSeenTutorial READ hasSeenTutorial WRITE setHasSeenTutorial NOTIFY changed)

public:
    explicit ChooserSettings(QObject *parent = 0);

    int mode() const { return m_mode; }
    void setMode(int mode);

    int count() const { return m_count; }
    void setCount(int count);

    bool soundEnabled() const { return m_soundEnabled; }
    void setSoundEnabled(bool enabled);

    bool vibrationEnabled() const { return m_vibrationEnabled; }
    void setVibrationEnabled(bool enabled);

    qreal circleSizeFactor() const { return m_circleSizeFactor; }
    void setCircleSizeFactor(qreal factor);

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

    bool hasSeenTutorial() const { return m_hasSeenTutorial; }
    void setHasSeenTutorial(bool seen);

    Q_INVOKABLE void cycleMode();
    Q_INVOKABLE void cycleCount();
    Q_INVOKABLE void resetDefaults();

    static QString settingsPath();

signals:
    void changed();

private:
    void load();
    void store();

    QSettings *m_settings;

    int m_mode;
    int m_count;
    bool m_soundEnabled;
    bool m_vibrationEnabled;
    qreal m_circleSizeFactor;
    int m_singleDelay;
    int m_groupDelay;
    int m_orderDelay;
    bool m_clearOnTouch;
    int m_circleLifetime;
    int m_groupCircleLifetime;
    int m_orderCircleLifetime;
    bool m_hasSeenTutorial;
};

#endif // CHOOSERSETTINGS_H
