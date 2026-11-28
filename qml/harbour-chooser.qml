/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

import "pages"

ApplicationWindow {
    id: app

    allowedOrientations: Orientation.All

    initialPage: Component {
        ChooserPage { }
    }

    cover: Qt.resolvedUrl("cover/CoverPage.qml")

    Timer {
        id: tutorialTimer
        interval: 0
        onTriggered: {
            if (!chooserSettings.hasSeenTutorial && !chooserSkipTutorial)
                pageStack.push(Qt.resolvedUrl("pages/TutorialPage.qml"))
        }
    }

    Component.onCompleted: tutorialTimer.start()

    // Used by --demo to produce a screenshot on devices where the window
    // grab path is unavailable.
    function openPage(url) {
        pageStack.push(Qt.resolvedUrl(url))
    }

    function captureTo(path) {
        contentItem.grabToImage(function(result) {
            var ok = result.saveToFile(path)
            console.log("CAPTURE " + path + " " + ok)
        })
    }
}
