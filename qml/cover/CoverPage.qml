/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

CoverBackground {
    id: cover

    function modeIcon() {
        if (chooserSettings.mode === 1)
            return Qt.resolvedUrl("../assets/mode-group.svg")
        if (chooserSettings.mode === 2)
            return Qt.resolvedUrl("../assets/mode-order.svg")
        return Qt.resolvedUrl("../assets/mode-single.svg")
    }

    function modeName() {
        if (chooserSettings.mode === 1)
            return qsTr("Group")
        if (chooserSettings.mode === 2)
            return qsTr("Order")
        return qsTr("Single")
    }

    Column {
        anchors.centerIn: parent
        width: parent.width
        spacing: Theme.paddingMedium

        Image {
            anchors.horizontalCenter: parent.horizontalCenter
            width: Theme.iconSizeLarge
            height: width
            source: cover.modeIcon()
            fillMode: Image.PreserveAspectFit
            smooth: true
        }

        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: qsTr("Chooser")
            color: Theme.primaryColor
            font.pixelSize: Theme.fontSizeLarge
        }

        Label {
            anchors.horizontalCenter: parent.horizontalCenter
            text: cover.modeName()
            color: Theme.highlightColor
            font.pixelSize: Theme.fontSizeSmall
        }
    }
}
