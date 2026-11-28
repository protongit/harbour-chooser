/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0
import harbour.chooser 1.0

Page {
    id: page

    allowedOrientations: Orientation.All
    backgroundColor: "black"
    backNavigation: false

    function modeName() {
        if (chooserSettings.mode === 1)
            return qsTr("Group")
        if (chooserSettings.mode === 2)
            return qsTr("Order")
        return qsTr("Single")
    }

    function modeHint() {
        if (chooserSettings.mode === 1)
            return qsTr("Place your fingers — Chooser splits them into teams")
        if (chooserSettings.mode === 2)
            return qsTr("Place your fingers — Chooser numbers them one by one")
        return qsTr("Place your fingers — Chooser picks for you")
    }

    function modeIcon() {
        if (chooserSettings.mode === 1)
            return Qt.resolvedUrl("../assets/mode-group.svg")
        if (chooserSettings.mode === 2)
            return Qt.resolvedUrl("../assets/mode-order.svg")
        return Qt.resolvedUrl("../assets/mode-single.svg")
    }

    ChooserBoard {
        id: board
        anchors.fill: parent
        engine: chooserEngine
    }

    // Idle hint. It disappears as soon as somebody touches the table.
    Column {
        id: hint
        anchors.centerIn: parent
        width: Math.min(parent.width - 2 * Theme.horizontalPageMargin,
                        2 * Theme.itemSizeLarge)
        spacing: Theme.paddingMedium

        opacity: chooserEngine.interactionActive ? 0 : 0.9
        visible: opacity > 0
        Behavior on opacity { NumberAnimation { duration: 220 } }

        Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            text: page.modeName()
            color: Theme.highlightColor
            font.pixelSize: Theme.fontSizeExtraLarge
        }

        Label {
            width: parent.width
            horizontalAlignment: Text.AlignHCenter
            wrapMode: Text.WordWrap
            text: page.modeHint()
            color: Theme.secondaryColor
            font.pixelSize: Theme.fontSizeSmall
        }
    }

    // Mode button: tap to cycle, long-press for settings.
    Item {
        id: modeButton
        width: Math.round(Theme.itemSizeSmall * 0.72)
        height: width
        x: Theme.paddingLarge
        y: Theme.paddingLarge + Theme.paddingLarge / 2
        opacity: chooserEngine.interactionActive ? 0 : 1
        enabled: !chooserEngine.interactionActive
        Behavior on opacity { NumberAnimation { duration: 180 } }

        property bool held: false

        Rectangle {
            anchors.fill: parent
            radius: width / 2
            color: modeArea.pressed ? Qt.rgba(1, 1, 1, 0.20) : Qt.rgba(1, 1, 1, 0.10)
            border.width: Math.max(1, Math.round(Theme.pixelRatio))
            border.color: Qt.rgba(1, 1, 1, 0.25)
            Behavior on color { ColorAnimation { duration: 120 } }
        }

        Image {
            anchors.centerIn: parent
            width: parent.width * 0.58
            height: width
            source: page.modeIcon()
            fillMode: Image.PreserveAspectFit
            smooth: true
        }

        MouseArea {
            id: modeArea
            anchors.fill: parent
            onPressed: modeButton.held = false
            onClicked: {
                if (!modeButton.held)
                    chooserSettings.cycleMode()
            }
            onPressAndHold: {
                modeButton.held = true
                chooserEngine.reset()
                pageStack.push(Qt.resolvedUrl("SettingsPage.qml"))
            }
        }
    }

    // Count button: fingers to pick (Single) or teams to build (Group).
    Item {
        id: countButton
        width: Math.round(Theme.itemSizeSmall * 0.72)
        height: width
        anchors.right: parent.right
        anchors.rightMargin: Theme.paddingLarge
        y: modeButton.y
        visible: chooserSettings.mode !== 2
        opacity: (visible && !chooserEngine.interactionActive) ? 1 : 0
        enabled: visible && !chooserEngine.interactionActive
        Behavior on opacity { NumberAnimation { duration: 180 } }

        Rectangle {
            anchors.fill: parent
            radius: width / 2
            color: countArea.pressed ? Qt.rgba(1, 1, 1, 0.20) : Qt.rgba(1, 1, 1, 0.10)
            border.width: Math.max(1, Math.round(Theme.pixelRatio))
            border.color: Qt.rgba(1, 1, 1, 0.25)
            Behavior on color { ColorAnimation { duration: 120 } }
        }

        Label {
            anchors.centerIn: parent
            text: chooserSettings.count
            color: Theme.primaryColor
            font.pixelSize: Theme.fontSizeExtraLarge
        }

        MouseArea {
            id: countArea
            anchors.fill: parent
            onClicked: chooserSettings.cycleCount()
        }
    }
}
