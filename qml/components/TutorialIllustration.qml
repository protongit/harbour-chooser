/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

/*
 * Small animated illustration used by the tutorial. Fingers are drawn as
 * coloured circles, with mode-specific highlights instead of bitmap assets.
 */
Item {
    id: root

    property string kind: "welcome"
    property var palette: ["#e85d75", "#f0a35e", "#7bc96f", "#4ea8de", "#b084cc"]
    property var teamColors: ["#4ea8de", "#f0a35e"]

    property var items: {
        var result = []
        var positions = [
            { x: 0.18, y: 0.34 },
            { x: 0.50, y: 0.18 },
            { x: 0.82, y: 0.34 },
            { x: 0.33, y: 0.66 },
            { x: 0.67, y: 0.66 }
        ]

        for (var i = 0; i < 5; ++i) {
            var item = {
                x: positions[i].x,
                y: positions[i].y,
                size: 0.21,
                color: root.palette[i],
                number: 0,
                icon: "",
                dim: false,
                highlight: false
            }

            if (root.kind === "single") {
                item.dim = (i !== 1)
                item.highlight = (i === 1)
                if (i === 1)
                    item.size = 0.25
            } else if (root.kind === "group") {
                item.color = i < 3 ? root.teamColors[0] : root.teamColors[1]
            } else if (root.kind === "order") {
                item.number = i + 1
            }

            result.push(item)
        }

        if (root.kind === "buttons") {
            result = [
                { x: 0.30, y: 0.50, size: 0.25, color: "#3a3a3a",
                  number: 0, icon: "../assets/mode-single.svg",
                  dim: false, highlight: false },
                { x: 0.70, y: 0.50, size: 0.25, color: "#3a3a3a",
                  number: 2, icon: "",
                  dim: false, highlight: false }
            ]
        }

        return result
    }

    Repeater {
        model: root.items

        delegate: Item {
            width: root.width * modelData.size
            height: width
            x: root.width * modelData.x - width / 2
            y: root.height * modelData.y - height / 2
            opacity: modelData.dim ? 0.3 : 1.0

            Rectangle {
                id: circle
                anchors.fill: parent
                radius: width / 2
                color: modelData.color
                border.width: modelData.highlight ? Math.max(2, width * 0.035) : 0
                border.color: "white"

                Rectangle {
                    width: parent.width * 1.28
                    height: width
                    anchors.centerIn: parent
                    radius: width / 2
                    color: "transparent"
                    border.width: Math.max(2, width * 0.025)
                    border.color: Qt.rgba(1, 1, 1, 0.45)
                    visible: modelData.highlight

                    SequentialAnimation on scale {
                        running: modelData.highlight
                        loops: Animation.Infinite
                        NumberAnimation {
                            to: 1.12
                            duration: 650
                            easing.type: Easing.InOutQuad
                        }
                        NumberAnimation {
                            to: 1.0
                            duration: 650
                            easing.type: Easing.InOutQuad
                        }
                    }
                }

                Label {
                    anchors.centerIn: parent
                    visible: modelData.number > 0
                    text: modelData.number
                    color: "#1b1b1b"
                    font.pixelSize: parent.width * 0.48
                    font.bold: true
                }

                Image {
                    anchors.centerIn: parent
                    width: parent.width * 0.52
                    height: width
                    visible: modelData.icon.length > 0
                    source: modelData.icon.length > 0
                            ? Qt.resolvedUrl(modelData.icon)
                            : ""
                    fillMode: Image.PreserveAspectFit
                    smooth: true
                }
            }

            SequentialAnimation on scale {
                loops: Animation.Infinite
                running: true
                PauseAnimation { duration: index * 110 }
                NumberAnimation {
                    to: 1.07
                    duration: 720
                    easing.type: Easing.InOutQuad
                }
                NumberAnimation {
                    to: 1.0
                    duration: 720
                    easing.type: Easing.InOutQuad
                }
            }
        }
    }
}
