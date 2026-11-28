/*
 * harbour-chooser — a native Sailfish OS port of Chooser
 * Based on Chooser, Copyright (C) 2025 UrAvgCode (GPL-3.0-or-later)
 */

import QtQuick 2.2
import Sailfish.Silica 1.0

/*
 * A slider whose value is stored in ChooserSettings. It commits on release
 * and re-aligns itself whenever the settings object changes (for example
 * after resetting the defaults).
 */
Item {
    id: root

    property string label
    property real minimum
    property real maximum
    property real stepSize: 1
    property real settingValue
    property string suffix: ""
    property int decimals: 0

    signal committed(real value)

    width: parent ? parent.width : 0
    height: slider.height

    Slider {
        id: slider
        width: parent.width
        label: root.label
        minimumValue: root.minimum
        maximumValue: root.maximum
        stepSize: root.stepSize
        value: root.settingValue
        valueText: (root.decimals === 0
                    ? Math.round(slider.value)
                    : slider.value.toFixed(root.decimals)) + root.suffix

        onDownChanged: {
            if (!down)
                root.committed(value)
        }
    }

    Connections {
        target: chooserSettings
        onChanged: slider.value = root.settingValue
    }
}
