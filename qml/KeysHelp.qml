import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Reelo

// The list of keyboard shortcuts (F1, or Keyboard shortcuts on the start page). Esc closes it;
// the arrow keys, Page Up and Page Down scroll it. What it lists is checked against Main.qml's
// Shortcuts by tests/gui/keys.test.mjs.
Popup {
    id: pop
    anchors.centerIn: Overlay.overlay
    modal: true
    focus: true
    padding: 0
    width: Math.min(540, parent ? parent.width - 40 : 540)
    height: Math.min(620, parent ? parent.height - 40 : 620)
    closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside
    onOpened: flick.forceActiveFocus()
    background: Rectangle {
        color: Theme.surface
        radius: Theme.radius
        border.color: Theme.border
    }

    /// Each group: a title and rows of [keys, what they do]. Keys are separated by two spaces.
    readonly property var groups: [
        { title: qsTr("Playing"), rows: [
            ["Space  K", qsTr("Play or pause")],
            ["Left  Right", qsTr("5 seconds back and on")],
            ["J  L", qsTr("10 seconds back and on")],
            ["Shift+Left  Shift+Right", qsTr("A minute back and on")],
            [",  .", qsTr("One frame back and on, while paused")],
            ["[  ]", qsTr("Slower and faster")],
            ["Backspace", qsTr("Normal speed")],
            ["P  N", qsTr("Previous and next in the queue")],
            ["Q", qsTr("Show or hide the queue")]] },
        { title: qsTr("Sound and subtitles"), rows: [
            ["Up  Down", qsTr("Louder and quieter")],
            ["M", qsTr("Mute")],
            ["A", qsTr("Next audio track")],
            ["V", qsTr("Next subtitles, or none")]] },
        { title: qsTr("Window"), rows: [
            ["F  F11", qsTr("Full screen")],
            ["Escape", qsTr("Leave the buttons, then full screen")],
            ["Ctrl+O", qsTr("Open files")],
            ["Ctrl+L", qsTr("Play from an address")],
            ["Ctrl+W", qsTr("Stop and go to the start page")],
            ["Ctrl+,", qsTr("Settings (in uQ Settings)")],
            ["F1", qsTr("This list")],
            ["Ctrl+Q", qsTr("Quit")]] }
    ]

    contentItem: ColumnLayout {
        spacing: 0
        RowLayout {
            Layout.fillWidth: true
            Label {
                textFormat: Text.PlainText
                Layout.fillWidth: true
                Layout.margins: 18
                text: qsTr("Keyboard shortcuts")
                font.family: Theme.fontUi
                font.pointSize: Theme.bodySize + 3
                font.weight: Font.DemiBold
                color: Theme.text
            }
            IconButton {
                Layout.rightMargin: 10
                iconName: "close"
                Accessible.name: qsTr("Close")
                onClicked: pop.close()
            }
        }
        Flickable {
            id: flick
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            contentHeight: list.implicitHeight
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: UqScrollBar {}
            function by(d) {
                contentY = Math.max(0, Math.min(Math.max(0, contentHeight - height), contentY + d));
            }
            Keys.onUpPressed: by(-48)
            Keys.onDownPressed: by(48)
            Keys.onPressed: ev => {
                if (ev.key === Qt.Key_PageDown || ev.key === Qt.Key_PageUp) {
                    by(ev.key === Qt.Key_PageDown ? height - 40 : 40 - height);
                    ev.accepted = true;
                }
            }
            ColumnLayout {
                id: list
                width: flick.width
                spacing: 2
                Repeater {
                    model: pop.groups
                    delegate: ColumnLayout {
                        id: group
                        required property var modelData
                        Layout.fillWidth: true
                        Layout.leftMargin: 18
                        Layout.rightMargin: 22
                        spacing: 2
                        Label {
                            textFormat: Text.PlainText
                            Layout.topMargin: 12
                            Layout.bottomMargin: 4
                            text: group.modelData.title
                            color: Theme.accent
                            font.family: Theme.fontUi
                            font.weight: Font.DemiBold
                        }
                        Repeater {
                            model: group.modelData.rows
                            delegate: RowLayout {
                                id: line
                                required property var modelData
                                Layout.fillWidth: true
                                spacing: 6
                                Accessible.role: Accessible.StaticText
                                Accessible.name: line.modelData[1] + ": " + line.modelData[0].replace(/  /g, ", ")
                                Label {
                                    textFormat: Text.PlainText
                                    Layout.fillWidth: true
                                    text: line.modelData[1]
                                    color: Theme.text
                                    font.family: Theme.fontUi
                                    elide: Text.ElideRight
                                }
                                Repeater {
                                    model: line.modelData[0].split("  ")
                                    delegate: Rectangle {
                                        id: chip
                                        required property string modelData
                                        implicitWidth: key.implicitWidth + 14
                                        implicitHeight: key.implicitHeight + 6
                                        radius: 5
                                        color: Theme.surfaceAlt
                                        border.color: Theme.border
                                        Label {
                                            textFormat: Text.PlainText
                                            id: key
                                            anchors.centerIn: parent
                                            text: chip.modelData
                                            color: Theme.text
                                            font.family: Theme.fontMono
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
                Item { implicitHeight: 14 }
            }
        }
    }
}
