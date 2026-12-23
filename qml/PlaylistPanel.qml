import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Reelo

// The queue, beside the video: click to play, × to take out.
Rectangle {
    id: panel
    signal closeRequested()
    color: Qt.alpha(Theme.surface, 0.96)
    border.color: Theme.border
    border.width: 1
    radius: Theme.radius

    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 6

        RowLayout {
            Layout.fillWidth: true
            Label {
                Layout.fillWidth: true
                textFormat: Text.PlainText
                text: qsTr("Queue") + "  ·  " + App.playlist.count
                color: Theme.text
                font.family: Theme.fontUi
                font.pointSize: Theme.bodySize
                font.weight: Font.DemiBold
            }
            IconButton {
                iconName: "close"
                tip: qsTr("Close the queue")
                size: 30
                onClicked: panel.closeRequested()
            }
        }

        ListView {
            id: list
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: App.playlist
            spacing: 2
            currentIndex: App.playlist.currentIndex
            ScrollBar.vertical: UqScrollBar {}
            Component.onCompleted: positionViewAtIndex(currentIndex, ListView.Center)

            delegate: ItemDelegate {
                id: row
                required property int index
                required property string title
                required property string kind
                required property bool isCurrent
                width: ListView.view.width - ListView.view.ScrollBar.vertical.room
                height: 40
                hoverEnabled: true
                focusPolicy: Qt.TabFocus
                Keys.onReturnPressed: click()
                Keys.onEnterPressed: click()
                // Before the window's own Space (pause) and Enter.
                Keys.onShortcutOverride: ev => ev.accepted = ev.key === Qt.Key_Space
                onActiveFocusChanged: if (activeFocus) ListView.view.positionViewAtIndex(index, ListView.Contain)
                Keys.onDeletePressed: App.playlist.remove(index)
                onClicked: App.playAt(index)
                Accessible.name: title

                background: UqPick {
                    id: pick
                    selected: row.isCurrent
                    hovered: row.hovered
                    focused: row.visualFocus
                }
                contentItem: RowLayout {
                    spacing: 8
                    Label {
                        textFormat: Text.PlainText
                        text: row.index + 1
                        color: pick.inkMuted
                        font.family: Theme.fontUi
                        font.pointSize: Theme.smallSize
                        font.features: { "tnum": 1 }
                        Layout.preferredWidth: 22
                        horizontalAlignment: Text.AlignRight
                    }
                    Label {
                        Layout.fillWidth: true
                        textFormat: Text.PlainText
                        text: row.title
                        elide: Text.ElideMiddle
                        color: pick.ink
                        font.family: Theme.fontUi
                        font.pointSize: Theme.bodySize
                        font.weight: row.isCurrent ? Font.DemiBold : Font.Normal
                    }
                    IconButton {
                        iconName: "close"
                        tip: qsTr("Take out of the queue")
                        size: 26
                        tint: pick.ink
                        ring: row.isCurrent ? pick.ink : Theme.accent
                        visible: row.hovered || row.activeFocus || activeFocus
                        onClicked: App.playlist.remove(row.index)
                    }
                }
            }
        }
    }
}
