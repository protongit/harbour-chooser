TARGET = harbour-chooser

CONFIG += sailfishapp c++11 link_pkgconfig
QT += quick dbus

PKGCONFIG += sailfishapp Qt5Multimedia

SOURCES += \
    src/main.cpp \
    src/chooserengine.cpp \
    src/chooserboard.cpp \
    src/choosersettings.cpp \
    src/chooserfeedback.cpp

HEADERS += \
    src/chooserengine.h \
    src/chooserboard.h \
    src/choosersettings.h \
    src/chooserfeedback.h

DISTFILES += \
    qml/harbour-chooser.qml \
    qml/pages/ChooserPage.qml \
    qml/pages/SettingsPage.qml \
    qml/pages/TutorialPage.qml \
    qml/components/SettingSlider.qml \
    qml/components/TutorialIllustration.qml \
    qml/components/PillButton.qml \
    qml/cover/CoverPage.qml \
    qml/assets/mode-single.svg \
    qml/assets/mode-group.svg \
    qml/assets/mode-order.svg \
    sounds/finger_down.wav \
    sounds/finger_up.wav \
    sounds/finger_chosen.wav \
    harbour-chooser.desktop \
    rpm/harbour-chooser.spec \
    README.md \
    CHANGELOG.md \
    CONTRIBUTING.md \
    SECURITY.md \
    PRIVACY.md \
    LICENSE \
    docs/PORT_NOTES.md \
    docs/PUBLISHING.md \
    tools/generate_icons.py \
    screenshots/single.png \
    screenshots/group.png \
    screenshots/order.png

sounds.files = \
    sounds/finger_down.wav \
    sounds/finger_up.wav \
    sounds/finger_chosen.wav
sounds.path = /usr/share/$${TARGET}/sounds
INSTALLS += sounds

license.files = LICENSE
license.path = /usr/share/$${TARGET}
INSTALLS += license

SAILFISHAPP_ICONS = 86x86 108x108 128x128 172x172 256x256
