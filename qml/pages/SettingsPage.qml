/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

import "../components"

Page {
    id: page

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height + Theme.paddingLarge

        Column {
            id: column
            width: parent.width

            PageHeader {
                title: qsTr("Settings")
            }

            SectionHeader {
                text: qsTr("General")
            }

            TextSwitch {
                automaticCheck: false
                text: qsTr("Sound")
                description: qsTr("Finger taps and the winning chime")
                checked: chooserSettings.soundEnabled
                onClicked: {
                    chooserSettings.soundEnabled = !chooserSettings.soundEnabled
                    if (chooserSettings.soundEnabled)
                        chooserFeedback.playFingerDown()
                }
            }

            TextSwitch {
                automaticCheck: false
                text: qsTr("Vibration")
                checked: chooserSettings.vibrationEnabled
                onClicked: {
                    chooserSettings.vibrationEnabled = !chooserSettings.vibrationEnabled
                    if (chooserSettings.vibrationEnabled)
                        chooserFeedback.vibrate(60)
                }
            }

            SectionHeader {
                text: qsTr("Display")
            }

            SettingSlider {
                label: qsTr("Circle size")
                minimum: 50
                maximum: 200
                stepSize: 5
                decimals: 0
                suffix: " %"
                settingValue: chooserSettings.circleSizeFactor * 100
                onCommitted: chooserSettings.circleSizeFactor = value / 100
            }

            SectionHeader {
                text: qsTr("Selection delay")
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                text: qsTr("How long the table waits after the last finger lands before choosing.")
                wrapMode: Text.WordWrap
                font.pixelSize: Theme.fontSizeExtraSmall
                color: Theme.secondaryColor
            }

            SettingSlider {
                label: qsTr("Single mode")
                minimum: 0.5
                maximum: 15
                stepSize: 0.5
                decimals: 1
                suffix: " s"
                settingValue: chooserSettings.singleDelay / 1000
                onCommitted: chooserSettings.singleDelay = Math.round(value * 1000)
            }

            SettingSlider {
                label: qsTr("Group mode")
                minimum: 0.5
                maximum: 15
                stepSize: 0.5
                decimals: 1
                suffix: " s"
                settingValue: chooserSettings.groupDelay / 1000
                onCommitted: chooserSettings.groupDelay = Math.round(value * 1000)
            }

            SettingSlider {
                label: qsTr("Order mode")
                minimum: 0.5
                maximum: 15
                stepSize: 0.5
                decimals: 1
                suffix: " s"
                settingValue: chooserSettings.orderDelay / 1000
                onCommitted: chooserSettings.orderDelay = Math.round(value * 1000)
            }

            SectionHeader {
                text: qsTr("Circle lifetime")
            }

            SettingSlider {
                label: qsTr("Single mode")
                minimum: 0.2
                maximum: 10
                stepSize: 0.1
                decimals: 1
                suffix: " s"
                settingValue: chooserSettings.circleLifetime / 1000
                onCommitted: chooserSettings.circleLifetime = Math.round(value * 1000)
            }

            SettingSlider {
                label: qsTr("Group mode")
                minimum: 0.2
                maximum: 10
                stepSize: 0.1
                decimals: 1
                suffix: " s"
                settingValue: chooserSettings.groupCircleLifetime / 1000
                onCommitted: chooserSettings.groupCircleLifetime = Math.round(value * 1000)
            }

            SettingSlider {
                label: qsTr("Order mode")
                minimum: 0.2
                maximum: 10
                stepSize: 0.1
                decimals: 1
                suffix: " s"
                settingValue: chooserSettings.orderCircleLifetime / 1000
                onCommitted: chooserSettings.orderCircleLifetime = Math.round(value * 1000)
            }

            TextSwitch {
                automaticCheck: false
                text: qsTr("Clear on touch")
                description: qsTr("A new touch clears the previous result immediately")
                checked: chooserSettings.clearOnTouch
                onClicked: chooserSettings.clearOnTouch = !chooserSettings.clearOnTouch
            }

            SectionHeader {
                text: qsTr("Help")
            }

            PillButton {
                anchors.horizontalCenter: parent.horizontalCenter
                text: qsTr("Show tutorial")
                onClicked: pageStack.push(Qt.resolvedUrl("TutorialPage.qml"))
            }

            PillButton {
                id: resetButton
                anchors.horizontalCenter: parent.horizontalCenter
                text: qsTr("Reset settings")
                onClicked: remorse.execute(resetButton,
                                           qsTr("Reset all settings?"),
                                           function() { chooserSettings.resetDefaults() })
            }

            Item {
                width: 1
                height: Theme.paddingLarge
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: qsTr("Based on Chooser by UrAvgCode\nGNU GPL v3 or later")
                font.pixelSize: Theme.fontSizeExtraSmall
                color: Theme.secondaryColor
            }
        }
    }

    RemorseItem {
        id: remorse
    }
}
