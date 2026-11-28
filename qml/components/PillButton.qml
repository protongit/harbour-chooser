/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

Item {
    id: root

    property alias text: label.text
    property bool primary: false

    signal clicked()

    implicitWidth: label.implicitWidth + 2 * Theme.paddingLarge
    implicitHeight: Math.round(Theme.itemSizeSmall * 0.48)
    width: implicitWidth
    height: implicitHeight
    opacity: enabled ? 1.0 : 0.4

    Rectangle {
        anchors.fill: parent
        radius: height / 2
        color: root.primary
               ? (mouse.pressed ? Qt.darker(Theme.highlightColor, 1.2)
                                : Theme.highlightColor)
               : (mouse.pressed ? Qt.rgba(1, 1, 1, 0.20)
                                : Qt.rgba(1, 1, 1, 0.10))
        border.width: root.primary ? 0 : Math.max(1, Math.round(Theme.pixelRatio))
        border.color: Qt.rgba(1, 1, 1, 0.25)
        Behavior on color { ColorAnimation { duration: 120 } }
    }

    Label {
        id: label
        anchors.centerIn: parent
        color: root.primary
               ? (Theme.colorScheme === Theme.LightOnDark ? "black" : "white")
               : Theme.primaryColor
        font.pixelSize: Theme.fontSizeSmall
        font.bold: root.primary
    }

    MouseArea {
        id: mouse
        anchors.fill: parent
        onClicked: root.clicked()
    }
}
