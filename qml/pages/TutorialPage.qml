/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

import "../components"

Page {
    id: page

    backNavigation: false

    property int index: 0

    property var pages: [
        {
            kind: "welcome",
            title: qsTr("Welcome to Chooser"),
            text: qsTr("Make quick, unbiased decisions with a touch. Place several fingers on the screen, wait a moment, and Chooser does the rest.")
        },
        {
            kind: "buttons",
            title: qsTr("How to use it"),
            text: qsTr("Tap the top-left button to switch between Single, Group and Order. Long-press it to open the settings.\n\nTap the top-right button to change how many fingers are picked or how many groups are made.")
        },
        {
            kind: "single",
            title: qsTr("Single mode"),
            text: qsTr("Chooser picks one random finger from everyone touching the screen. Raise the count to pick several fingers at once.")
        },
        {
            kind: "group",
            title: qsTr("Group mode"),
            text: qsTr("All fingers are shuffled into balanced teams. The number button sets how many teams are created.")
        },
        {
            kind: "order",
            title: qsTr("Order mode"),
            text: qsTr("Every finger is numbered in a random order, one after another, until the whole group has a place.")
        }
    ]

    property var currentPage: pages[index]

    function finish() {
        chooserSettings.hasSeenTutorial = true
        pageStack.pop()
    }

    function next() {
        if (index < pages.length - 1)
            index += 1
        else
            finish()
    }

    function back() {
        if (index > 0)
            index -= 1
    }

    SilicaFlickable {
        anchors.fill: parent
        contentHeight: column.height + Theme.paddingLarge

        Column {
            id: column
            width: parent.width
            spacing: Theme.paddingMedium

            Item {
                width: 1
                height: Theme.paddingLarge
            }

            Item {
                width: parent.width
                height: Theme.itemSizeSmall

                PillButton {
                    anchors.right: parent.right
                    anchors.rightMargin: Theme.horizontalPageMargin
                    anchors.verticalCenter: parent.verticalCenter
                    text: qsTr("Skip")
                    onClicked: page.finish()
                }
            }

            TutorialIllustration {
                anchors.horizontalCenter: parent.horizontalCenter
                width: Math.min(parent.width * 0.82, Theme.itemSizeLarge * 2.6)
                height: width * 0.62
                kind: page.currentPage.kind
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: page.currentPage.title
                color: Theme.highlightColor
                font.pixelSize: Theme.fontSizeLarge
            }

            Label {
                x: Theme.horizontalPageMargin
                width: parent.width - 2 * Theme.horizontalPageMargin
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: page.currentPage.text
                color: Theme.primaryColor
                font.pixelSize: Theme.fontSizeMedium
            }

            Item {
                width: 1
                height: Theme.paddingMedium
            }

            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: Theme.paddingSmall

                Repeater {
                    model: page.pages.length

                    Rectangle {
                        width: index === page.index
                               ? Math.round(Theme.paddingMedium)
                               : Math.round(Theme.paddingSmall * 0.7)
                        height: Math.round(Theme.paddingSmall * 0.7)
                        radius: height / 2
                        anchors.verticalCenter: parent.verticalCenter
                        color: index === page.index
                               ? Theme.highlightColor
                               : Theme.rgba(Theme.primaryColor, 0.25)
                    }
                }
            }

            Item {
                width: 1
                height: Theme.paddingMedium
            }

            Row {
                anchors.horizontalCenter: parent.horizontalCenter
                spacing: Theme.paddingMedium

                PillButton {
                    width: Math.round(Theme.itemSizeLarge * 1.1)
                    visible: page.index > 0
                    text: qsTr("Back")
                    onClicked: page.back()
                }

                PillButton {
                    width: Math.round(Theme.itemSizeLarge * 1.1)
                    primary: true
                    text: page.index === page.pages.length - 1
                          ? qsTr("Done")
                          : qsTr("Next")
                    onClicked: page.next()
                }
            }
        }
    }
}
