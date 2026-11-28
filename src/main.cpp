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

#include <QtQuick>

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QIcon>
#include <QImage>
#include <QMap>
#include <QPixmap>
#include <QSet>
#include <QStandardPaths>
#include <QTextStream>
#include <QTimer>
#include <QTouchDevice>
#include <QTouchEvent>

#include <algorithm>

#include <sailfishapp.h>

#include "chooserboard.h"
#include "chooserengine.h"
#include "chooserfeedback.h"
#include "choosersettings.h"

namespace {

QString logPath()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + QStringLiteral("/chooser.log");
}

void messageHandler(QtMsgType type, const QMessageLogContext &, const QString &message)
{
    const char *level = "debug";
    switch (type) {
    case QtWarningMsg:
        level = "warning";
        break;
    case QtCriticalMsg:
        level = "critical";
        break;
    case QtFatalMsg:
        level = "fatal";
        break;
    default:
        break;
    }

    QFile file(logPath());
    if (file.open(QIODevice::WriteOnly | QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << QDateTime::currentDateTime().toString(Qt::ISODate)
            << ' ' << level << ": " << message << '\n';
    }

    fprintf(stderr, "%s: %s\n", level, qPrintable(message));
}

void installMessageHandler()
{
    const QString path = logPath();
    QFile file(path);
    if (file.exists() && file.size() > 64 * 1024)
        file.remove();

    qInstallMessageHandler(messageHandler);
}

void advance(ChooserEngine &engine, int millis)
{
    int remaining = millis;
    while (remaining > 0) {
        const int step = qMin(16, remaining);
        engine.tick(step);
        remaining -= step;
    }
}

int testFailures = 0;

void check(bool condition, const char *name)
{
    if (condition) {
        fprintf(stdout, "PASS  %s\n", name);
    } else {
        fprintf(stdout, "FAIL  %s\n", name);
        ++testFailures;
    }
}

int runTouchTest()
{
    testFailures = 0;
    fprintf(stdout, "harbour-chooser touch path test\n");

    QTouchDevice device;
    device.setName(QStringLiteral("test-touchscreen"));
    device.setType(QTouchDevice::TouchScreen);
    device.setCapabilities(QTouchDevice::Position);
    device.setMaximumTouchPoints(10);

    ChooserEngine engine;
    engine.setMode(ChooserEngine::SingleMode);
    engine.setCount(1);
    engine.setSingleDelay(500);
    engine.setBaseRadius(100);

    ChooserBoard board;
    board.setEngine(&engine);
    board.setSize(QSizeF(1000, 2000));

    QList<QTouchEvent::TouchPoint> pressed;
    for (int i = 0; i < 5; ++i) {
        QTouchEvent::TouchPoint point;
        point.setId(i);
        point.setState(Qt::TouchPointPressed);
        point.setPos(QPointF(100.0 + i * 50.0, 300.0));
        point.setScenePos(point.pos());
        point.setScreenPos(point.pos());
        pressed.append(point);
    }

    QTouchEvent begin(QEvent::TouchBegin, &device, Qt::NoModifier,
                      Qt::TouchPointPressed, pressed);
    QCoreApplication::sendEvent(&board, &begin);
    check(engine.activeCount() == 5, "touch: five pressed points create five circles");

    QList<QTouchEvent::TouchPoint> moved;
    for (int i = 0; i < 5; ++i) {
        QTouchEvent::TouchPoint point;
        point.setId(i);
        point.setState(Qt::TouchPointMoved);
        point.setPos(QPointF(110.0 + i * 50.0, 320.0));
        point.setScenePos(point.pos());
        point.setScreenPos(point.pos());
        moved.append(point);
    }

    QTouchEvent update(QEvent::TouchUpdate, &device, Qt::NoModifier,
                       Qt::TouchPointMoved, moved);
    QCoreApplication::sendEvent(&board, &update);
    check(qAbs(engine.activeCircles().at(0).pos.x() - 110.0) < 0.01,
          "touch: moved points update the circles");

    advance(engine, 700);
    check(engine.winnerChosen(), "touch: selection runs after the delay");
    check(engine.activeCount() == 1, "touch: only the winner stays active");

    QList<QTouchEvent::TouchPoint> released;
    for (int i = 0; i < 5; ++i) {
        QTouchEvent::TouchPoint point;
        point.setId(i);
        point.setState(Qt::TouchPointReleased);
        point.setPos(QPointF(110.0 + i * 50.0, 320.0));
        point.setScenePos(point.pos());
        point.setScreenPos(point.pos());
        released.append(point);
    }

    QTouchEvent end(QEvent::TouchEnd, &device, Qt::NoModifier,
                    Qt::TouchPointReleased, released);
    QCoreApplication::sendEvent(&board, &end);
    advance(engine, 2000);
    check(engine.activeCount() == 0, "touch: released fingers clear the table");
    check(!engine.interactionActive(), "touch: the round is fully reset");

    fprintf(stdout, "%s (%d failure%s)\n",
            testFailures == 0 ? "TOUCHTEST OK" : "TOUCHTEST FAILED",
            testFailures,
            testFailures == 1 ? "" : "s");
    return testFailures == 0 ? 0 : 1;
}

int runSelfTest()
{
    testFailures = 0;
    fprintf(stdout, "harbour-chooser engine self-test\n");

    // 1. Single mode picks exactly one finger and drops the rest.
    {
        ChooserEngine engine;
        engine.seed(1234);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::SingleMode);
        engine.setCount(1);
        engine.setSingleDelay(1000);

        engine.touchDown(1, QPointF(100, 100));
        engine.touchDown(2, QPointF(200, 200));
        engine.touchDown(3, QPointF(300, 300));
        engine.touchDown(4, QPointF(400, 400));
        advance(engine, 1000);

        check(engine.winnerChosen(), "single: winner chosen after delay");
        check(engine.activeCount() == 1, "single: one finger remains active");
        check(engine.winnerCount() == 1, "single: exactly one winner");
        check(engine.deadCircles().size() == 3, "single: three losers shrink away");
        check(engine.backgroundColor() != QColor(Qt::black),
              "single: background takes the winner colour");
    }

    // 2. Single mode with count = 2 keeps two winners.
    {
        ChooserEngine engine;
        engine.seed(7);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::SingleMode);
        engine.setCount(2);
        engine.setSingleDelay(500);

        for (int i = 0; i < 5; ++i)
            engine.touchDown(i + 1, QPointF(100 + i * 50, 200));
        advance(engine, 500);

        check(engine.winnerCount() == 2, "single: count 2 keeps two winners");
        check(engine.activeCount() == 2, "single: count 2 active set is two");
    }

    // 3. Group mode splits every finger into balanced teams.
    {
        ChooserEngine engine;
        engine.seed(99);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::GroupMode);
        engine.setCount(2);
        engine.setGroupDelay(800);

        for (int i = 0; i < 5; ++i)
            engine.touchDown(i + 1, QPointF(100 + i * 50, 200));
        advance(engine, 800);

        QSet<QRgb> colors;
        QList<int> sizes;
        QMap<QRgb, int> counts;
        for (int i = 0; i < engine.activeCircles().size(); ++i) {
            const ChooserCircle &circle = engine.activeCircles().at(i);
            colors.insert(circle.targetColor.rgb());
            ++counts[circle.targetColor.rgb()];
        }
        QList<int> groupSizes = counts.values();
        std::sort(groupSizes.begin(), groupSizes.end());

        check(engine.winnerChosen(), "group: selection ran");
        check(engine.winnerCount() == 5, "group: every finger is a winner");
        check(colors.size() == 2, "group: two distinct team colours");
        check(groupSizes == QList<int>() << 2 << 3, "group: teams split 3 + 2");

        advance(engine, 120);
        bool blended = true;
        for (int i = 0; i < engine.activeCircles().size(); ++i) {
            if (engine.activeCircles().at(i).blend <= 0.0)
                blended = false;
        }
        check(blended, "group: colour blend animation started");
    }

    // 4. Order mode numbers every finger exactly once.
    {
        ChooserEngine engine;
        engine.seed(2024);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::OrderMode);
        engine.setCount(1);
        engine.setOrderDelay(500);

        for (int i = 0; i < 5; ++i)
            engine.touchDown(i + 1, QPointF(100 + i * 50, 200));
        advance(engine, 5000);

        QSet<int> numbers;
        for (int i = 0; i < engine.activeCircles().size(); ++i) {
            const ChooserCircle &circle = engine.activeCircles().at(i);
            if (circle.number > 0)
                numbers.insert(circle.number);
        }

        check(engine.winnerCount() == 5, "order: all fingers were picked");
        check(numbers.size() == 5, "order: five distinct numbers");
        check(numbers.contains(1) && numbers.contains(5),
              "order: numbering runs from 1 to 5");
    }

    // 5. A touch after a selection starts a new round (clear on touch).
    {
        ChooserEngine engine;
        engine.seed(5);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::SingleMode);
        engine.setCount(1);
        engine.setSingleDelay(500);
        engine.setClearOnTouch(true);

        engine.touchDown(1, QPointF(100, 100));
        engine.touchDown(2, QPointF(200, 200));
        advance(engine, 600);
        check(engine.winnerChosen(), "reset: first round selected a winner");

        engine.touchDown(3, QPointF(300, 300));
        check(!engine.winnerChosen(), "reset: new touch clears the previous round");
        check(engine.activeCount() == 1, "reset: new finger is the only active one");
    }

    // 6. One finger is not enough to choose between.
    {
        ChooserEngine engine;
        engine.seed(11);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::SingleMode);
        engine.setCount(1);
        engine.setSingleDelay(500);

        engine.touchDown(1, QPointF(100, 100));
        advance(engine, 1000);
        check(!engine.winnerChosen(), "single: one finger does not select");
    }

    // 7. Lifting every finger after a pick resets after the lifetime.
    {
        ChooserEngine engine;
        engine.seed(6);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::SingleMode);
        engine.setCount(1);
        engine.setSingleDelay(500);
        engine.setCircleLifetime(400);

        engine.touchDown(1, QPointF(100, 100));
        engine.touchDown(2, QPointF(200, 200));
        advance(engine, 600);

        for (int i = 1; i <= 2; ++i)
            engine.touchUp(i);
        advance(engine, 800);

        check(engine.activeCount() == 0, "reset: table is empty after the lifetime");
        check(engine.deadCircles().isEmpty(), "reset: fading circles are gone");
        check(!engine.winnerChosen(), "reset: the round flag is cleared");
        check(!engine.interactionActive(), "reset: top buttons are visible again");
    }

    // 8. Clear-on-touch disabled leaves the result on screen.
    {
        ChooserEngine engine;
        engine.seed(8);
        engine.setBaseRadius(100);
        engine.setMode(ChooserEngine::SingleMode);
        engine.setCount(1);
        engine.setSingleDelay(500);
        engine.setClearOnTouch(false);

        engine.touchDown(1, QPointF(100, 100));
        engine.touchDown(2, QPointF(200, 200));
        advance(engine, 600);
        engine.touchDown(3, QPointF(300, 300));

        check(engine.winnerChosen(), "clear-on-touch off: result is kept");
    }

    fprintf(stdout, "%s (%d failure%s)\n",
            testFailures == 0 ? "SELFTEST OK" : "SELFTEST FAILED",
            testFailures,
            testFailures == 1 ? "" : "s");

    return testFailures == 0 ? 0 : 1;
}

QString qmlRoot()
{
    const QByteArray overrideDir = qgetenv("CHOOSER_QML_DIR");
    if (!overrideDir.isEmpty())
        return QString::fromLocal8Bit(overrideDir);

    const QString installed = SailfishApp::pathTo(QStringLiteral("qml")).toLocalFile();
    if (QFileInfo(installed).isDir())
        return installed;

    const QString local = QDir::currentPath() + QStringLiteral("/qml");
    if (QFileInfo(local).isDir())
        return local;

    return installed;
}

void runDemo(QQuickView *view, ChooserEngine *engine, ChooserSettings *settings,
             const QString &mode, bool keep)
{
    if (mode == QStringLiteral("tutorial")
            || mode == QStringLiteral("idle")
            || mode == QStringLiteral("settings")) {
        if (mode == QStringLiteral("settings")) {
            QTimer::singleShot(600, [view]() {
                QMetaObject::invokeMethod(view->rootObject(), "openPage",
                                          Q_ARG(QVariant,
                                                QStringLiteral("pages/SettingsPage.qml")));
            });
        }
        if (!keep) {
            const QString path = QStringLiteral("/tmp/chooser-demo-%1.png").arg(mode);
            // The first attempt can race the compositor mapping the window.
            QTimer::singleShot(1500, [view, path]() {
                QMetaObject::invokeMethod(view->rootObject(), "captureTo",
                                          Q_ARG(QVariant, path));
            });
            QTimer::singleShot(2600, [view, path]() {
                QMetaObject::invokeMethod(view->rootObject(), "captureTo",
                                          Q_ARG(QVariant, path));
            });
            QTimer::singleShot(3600, []() { QCoreApplication::quit(); });
        }
        return;
    }

    const int targetMode = mode == QStringLiteral("group") ? 1
                         : mode == QStringLiteral("order") ? 2 : 0;
    const int originalMode = settings->mode();
    const int originalCount = settings->count();

    QTimer::singleShot(700, [view, engine, settings, targetMode]() {
        settings->setMode(targetMode);
        settings->setCount(targetMode == 1 ? 2 : 1);
        engine->setSingleDelay(700);
        engine->setGroupDelay(700);
        engine->setOrderDelay(700);

        const qreal w = view->width();
        const qreal h = view->height();
        const QPointF points[5] = {
            QPointF(0.22 * w, 0.36 * h),
            QPointF(0.50 * w, 0.24 * h),
            QPointF(0.78 * w, 0.36 * h),
            QPointF(0.36 * w, 0.64 * h),
            QPointF(0.64 * w, 0.64 * h)
        };
        for (int i = 0; i < 5; ++i)
            engine->touchDown(i + 1, points[i]);
    });

    const int shotDelay = targetMode == 2 ? 4300 : 2200;
    QTimer::singleShot(shotDelay, [view, settings, originalMode, originalCount, mode, keep]() {
        if (!keep) {
            const QString path = QStringLiteral("/tmp/chooser-demo-%1.png").arg(mode);
            QMetaObject::invokeMethod(view->rootObject(), "captureTo",
                                      Q_ARG(QVariant, path));
            QTimer::singleShot(600, [view, path]() {
                QMetaObject::invokeMethod(view->rootObject(), "captureTo",
                                          Q_ARG(QVariant, path));
            });
            QTimer::singleShot(1600, [settings, originalMode, originalCount]() {
                settings->setMode(originalMode);
                settings->setCount(originalCount);
                QCoreApplication::quit();
            });
        }
    });
}

int runQmlCheck(ChooserEngine *engine, ChooserSettings *settings, ChooserFeedback *feedback)
{
    const QString root = qmlRoot();
    fprintf(stdout, "QML root: %s\n", qPrintable(root));

    QQmlEngine qmlEngine;
    qmlEngine.rootContext()->setContextProperty(QStringLiteral("chooserEngine"), engine);
    qmlEngine.rootContext()->setContextProperty(QStringLiteral("chooserSettings"), settings);
    qmlEngine.rootContext()->setContextProperty(QStringLiteral("chooserFeedback"), feedback);
    qmlEngine.rootContext()->setContextProperty(QStringLiteral("chooserSkipTutorial"), true);

    const QStringList files = QStringList()
        << QStringLiteral("harbour-chooser.qml")
        << QStringLiteral("pages/ChooserPage.qml")
        << QStringLiteral("pages/SettingsPage.qml")
        << QStringLiteral("pages/TutorialPage.qml")
        << QStringLiteral("cover/CoverPage.qml");

    int failures = 0;
    for (int i = 0; i < files.size(); ++i) {
        const QString path = root + QLatin1Char('/') + files.at(i);
        QQmlComponent component(&qmlEngine, QUrl::fromLocalFile(path));
        if (component.isError()) {
            fprintf(stdout, "FAIL  %s\n", qPrintable(files.at(i)));
            const QList<QQmlError> errors = component.errors();
            for (int e = 0; e < errors.size(); ++e)
                fprintf(stdout, "      %s\n", qPrintable(errors.at(e).toString()));
            ++failures;
            continue;
        }

        QObject *object = component.create();
        if (!object) {
            fprintf(stdout, "FAIL  %s (could not create)\n", qPrintable(files.at(i)));
            ++failures;
            continue;
        }

        delete object;
        fprintf(stdout, "PASS  %s\n", qPrintable(files.at(i)));
    }

    fprintf(stdout, "%s (%d failure%s)\n",
            failures == 0 ? "QMLCHECK OK" : "QMLCHECK FAILED",
            failures,
            failures == 1 ? "" : "s");
    return failures == 0 ? 0 : 1;
}

} // namespace

int main(int argc, char *argv[])
{
    bool selfTest = false;
    bool touchTest = false;
    bool iconCheck = false;
    bool qmlCheck = false;
    bool hapticCheck = false;
    bool demoKeep = false;
    QString demoMode;
    for (int i = 1; i < argc; ++i) {
        if (qstrcmp(argv[i], "--selftest") == 0)
            selfTest = true;
        else if (qstrcmp(argv[i], "--touchtest") == 0)
            touchTest = true;
        else if (qstrcmp(argv[i], "--iconcheck") == 0)
            iconCheck = true;
        else if (qstrcmp(argv[i], "--qmlcheck") == 0)
            qmlCheck = true;
        else if (qstrcmp(argv[i], "--hapticcheck") == 0)
            hapticCheck = true;
        else if (qstrcmp(argv[i], "--demo") == 0)
            demoMode = QStringLiteral("single");
        else if (qstrncmp(argv[i], "--demo=", 7) == 0)
            demoMode = QString::fromLocal8Bit(argv[i] + 7);
        else if (qstrcmp(argv[i], "--keep") == 0)
            demoKeep = true;
    }

    QCoreApplication::setOrganizationName(QStringLiteral("org.hensip"));
    QCoreApplication::setApplicationName(QStringLiteral("harbour-chooser"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));
    installMessageHandler();

    if (selfTest) {
        QCoreApplication app(argc, argv);
        return runSelfTest();
    }

    if (qmlCheck)
        qputenv("QT_QPA_PLATFORM", "minimal");

    QScopedPointer<QGuiApplication> app(SailfishApp::application(argc, argv));

    if (touchTest)
        return runTouchTest();

    if (iconCheck) {
        const QStringList themes = QStringList()
            << QStringLiteral("hicolor") << QStringLiteral("sailfish");
        int found = 0;
        for (int i = 0; i < themes.size(); ++i) {
            QIcon::setThemeName(themes.at(i));
            const QIcon icon = QIcon::fromTheme(QStringLiteral("harbour-chooser"));
            const QPixmap pixmap = icon.pixmap(256, 256);
            if (!pixmap.isNull()) {
                ++found;
                pixmap.save(QStringLiteral("/tmp/chooser-theme-%1.png").arg(themes.at(i)));
            }
            qDebug() << "Chooser: icon theme" << themes.at(i)
                     << "sizes" << icon.availableSizes()
                     << "pixmap" << pixmap.size();
        }
        return found > 0 ? 0 : 1;
    }

    qmlRegisterType<ChooserBoard>("harbour.chooser", 1, 0, "ChooserBoard");
    qmlRegisterUncreatableType<ChooserEngine>("harbour.chooser", 1, 0,
                                              "ChooserEngine",
                                              QStringLiteral("Provided by the application"));

    ChooserEngine engine;
    ChooserSettings settings;
    ChooserFeedback feedback;

    QObject::connect(&engine, &ChooserEngine::fingerDownSound,
                     &feedback, &ChooserFeedback::playFingerDown);
    QObject::connect(&engine, &ChooserEngine::fingerUpSound,
                     &feedback, &ChooserFeedback::playFingerUp);
    QObject::connect(&engine, &ChooserEngine::chosenSound,
                     &feedback, &ChooserFeedback::playFingerChosen);
    QObject::connect(&engine, &ChooserEngine::vibrateRequested,
                     &feedback, &ChooserFeedback::vibrate);

    const auto applySettings = [&]() {
        engine.setMode(settings.mode());
        engine.setCount(settings.count());
        engine.setCircleSizeFactor(settings.circleSizeFactor());
        engine.setSingleDelay(settings.singleDelay());
        engine.setGroupDelay(settings.groupDelay());
        engine.setOrderDelay(settings.orderDelay());
        engine.setClearOnTouch(settings.clearOnTouch());
        engine.setCircleLifetime(settings.circleLifetime());
        engine.setGroupCircleLifetime(settings.groupCircleLifetime());
        engine.setOrderCircleLifetime(settings.orderCircleLifetime());
        feedback.setSoundEnabled(settings.soundEnabled());
        feedback.setVibrationEnabled(settings.vibrationEnabled());
    };

    QObject::connect(&settings, &ChooserSettings::changed, applySettings);
    applySettings();

    if (hapticCheck) {
        feedback.setVibrationEnabled(true);
        feedback.vibrate(100);
        feedback.playFingerChosen();
        QTimer::singleShot(1200, []() { QCoreApplication::quit(); });
        return app->exec();
    }

    if (qmlCheck)
        return runQmlCheck(&engine, &settings, &feedback);

    QScopedPointer<QQuickView> view(SailfishApp::createView());
    view->rootContext()->setContextProperty(QStringLiteral("chooserEngine"), &engine);
    view->rootContext()->setContextProperty(QStringLiteral("chooserSettings"), &settings);
    view->rootContext()->setContextProperty(QStringLiteral("chooserFeedback"), &feedback);
    view->rootContext()->setContextProperty(QStringLiteral("chooserSkipTutorial"),
                                            !demoMode.isEmpty() && demoMode != QStringLiteral("tutorial"));

    const QString mainQml = qmlRoot() + QStringLiteral("/harbour-chooser.qml");
    view->setSource(QUrl::fromLocalFile(mainQml));
    if (view->status() == QQuickView::Error) {
        const QList<QQmlError> errors = view->errors();
        for (int i = 0; i < errors.size(); ++i)
            qWarning() << errors.at(i).toString();
    }
    view->show();

    if (!demoMode.isEmpty())
        runDemo(view.data(), &engine, &settings, demoMode, demoKeep);

    return app->exec();
}
