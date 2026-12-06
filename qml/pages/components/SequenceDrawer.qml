import QtQuick 2.0
import Sailfish.Silica 1.0

ActionDrawer {
    id: sequenceDrawer

    property var audioEngine: null
    property var sequencePresets: []
    property string activeSequence: ""
    property string notice: ""

    signal sequenceSelected(string sequence)
    signal sequenceDeselected()
    signal importRequested()

    onNoticeChanged: noticeTimer.restart()

    Column {
        id: contentColumn

        width: parent.width
        spacing: Theme.paddingSmall

        Repeater {
            model: sequenceDrawer.sequencePresets

            // ListItem provides the press-and-hold gesture and
            // expands itself when the context menu opens (the
            // menu docks below the row, into the flickable of
            // ActionDrawer). Never set "height" on it — use
            // contentHeight, otherwise the menu overlays the row
            // instead of pushing the content up.
            delegate: ListItem {
                id: sequenceItem

                contentHeight: Theme.itemSizeSmall

                // Imported sequences can be removed with a long
                // press; built-in presets have no context menu.
                menu: sequenceDrawer.audioEngine !== null
                      && sequenceDrawer.audioEngine.isImportedSequence(
                             modelData)
                      ? removeMenu : null

                Component {
                    id: removeMenu

                    ContextMenu {
                        MenuItem {
                            text: qsTr("Remove")

                            onClicked: {
                                if (sequenceDrawer.activeSequence
                                        === modelData)
                                    sequenceDrawer
                                        .sequenceDeselected()

                                sequenceDrawer.audioEngine
                                    .removeImportedSequence(
                                        modelData)
                            }
                        }
                    }
                }

                function toggle() {
                    if (sequenceDrawer.activeSequence === modelData)
                        sequenceDrawer.sequenceDeselected()
                    else
                        sequenceDrawer.sequenceSelected(modelData)
                }

                onClicked: sequenceItem.toggle()

                Switch {
                    id: indicator

                    anchors.left: parent.left
                    anchors.leftMargin: Theme.horizontalPageMargin
                    anchors.verticalCenter: parent.verticalCenter

                    // The row state lives in activeSequence; the
                    // switch must not flip itself.
                    automaticCheck: false
                    checked: sequenceDrawer.activeSequence
                             === modelData

                    onClicked: sequenceItem.toggle()
                }

                Label {
                    anchors.left: indicator.right
                    anchors.leftMargin: Theme.paddingMedium
                    anchors.right: parent.right
                    anchors.rightMargin: Theme.horizontalPageMargin
                    anchors.verticalCenter: parent.verticalCenter

                    text: modelData
                    font.pixelSize: Theme.fontSizeMedium
                    truncationMode: TruncationMode.Fade
                    color: sequenceItem.highlighted
                           ? Theme.highlightColor
                           : Theme.primaryColor
                }
            }
        }

        // Wrapper Item so the button centers itself regardless
        // of its implicit width (horizontal anchors are not
        // allowed directly inside a Column).
        Item {
            width: parent.width
            height: importButton.height

            Button {
                id: importButton

                anchors.centerIn: parent

                text: qsTr("Import SBaGen File")
                icon.source: "image://theme/icon-m-add"

                onClicked: sequenceDrawer.importRequested()
            }
        }

        Label {
            width: parent.width - 2 * Theme.horizontalPageMargin

            text: sequenceDrawer.notice
            visible: sequenceDrawer.notice !== ""
            color: Theme.secondaryColor
            font.pixelSize: Theme.fontSizeExtraSmall
            wrapMode: Text.WordWrap

            Timer {
                id: noticeTimer

                interval: 5000
                repeat: false

                onTriggered: sequenceDrawer.notice = ""
            }
        }
    }
}
