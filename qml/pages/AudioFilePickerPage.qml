import QtQuick 2.0
import Sailfish.Silica 1.0
import Qt.labs.folderlistmodel 2.1

Dialog {
    id: picker

    objectName: "AudioFilePickerPage"

    property string selectionMode: "file"
    property bool filePicked: false

    // The sequence file selected for import. Sequence files are
    // only selected on tap; the actual import happens after the
    // naming dialog (see MainPage.openSequenceImportPicker).
    property url pickedFile: ""
    property string pickedFileName: ""

    // File types offered by the picker; override for other file
    // types (e.g. SBaGen sequence import).
    property var nameFilters: [
        "*.mp3", "*.MP3", "*.wav", "*.WAV",
        "*.ogg", "*.OGG", "*.oga", "*.OGA",
        "*.flac", "*.FLAC", "*.m4a", "*.M4A",
        "*.aac", "*.AAC", "*.opus", "*.OPUS",
        "*.wma", "*.WMA", "*.aif", "*.AIF",
        "*.aiff", "*.AIFF", "*.m4b", "*.M4B",
        "*.3gp", "*.3GP"
    ]

    // Dialog header accept button text ("Use Folder" for audio
    // folder selection, "Add" for file import).
    property string acceptText: qsTr("Use Folder")

    property string emptyText: qsTr("No audio files or folders")

    property url homeFolder: StandardPaths.music !== ""
                             ? StandardPaths.music
                             : StandardPaths.home

    property url currentFolder: homeFolder

    signal fileSelected(url fileUrl, string fileName)
    signal folderSelected(url folderUrl, string folderName)

    allowedOrientations: Orientation.All

    function normalizedPath(value) {
        var path = value.toString()
        if (path.indexOf("file://") === 0)
            path = path.substring(7)
        return path.replace(/\/+$/, "") || "/"
    }

    function isSequenceFile(fileName) {
        var name = fileName.toString().toLowerCase()
        return name.lastIndexOf(".sbg") === name.length - 4
               || name.lastIndexOf(".txt") === name.length - 4
    }

    property bool atHome:
        normalizedPath(currentFolder) === normalizedPath(homeFolder)

    property bool hasFiles: folderModel.count > 0

    function displayPath() {
        var current = normalizedPath(currentFolder)
        var music = normalizedPath(homeFolder)
        if (current === music)
            return "Music"
        if (current.indexOf(music + "/") === 0)
            return "Music" + current.substring(music.length)
        return current
    }

    function selectCurrentFolder() {
        var path = normalizedPath(currentFolder)
        var parts = path.split("/")
        var name = parts.length > 0 ? parts[parts.length - 1] : path

        if (name === "")
            name = qsTr("Music")

        picker.folderSelected(currentFolder, name)
    }

    function fileIconSource(fileName, isDir) {
        if (isDir)
            return "image://theme/icon-m-file-folder"

        var name = fileName.toString().toLowerCase()
        var audio = [".mp3", ".wav", ".ogg", ".oga", ".flac",
                     ".m4a", ".m4b", ".aac", ".opus", ".wma",
                     ".aif", ".aiff", ".3gp"]

        for (var i = 0; i < audio.length; i++) {
            if (name.length >= audio[i].length
                    && name.lastIndexOf(audio[i])
                       === name.length - audio[i].length)
                return "image://theme/icon-m-file-audio"
        }

        return "image://theme/icon-m-file-doc"
    }

    canAccept: hasFiles

    onAccepted: {
        if (!filePicked) {
            // Nothing was selected: accepting must not chain into
            // the naming dialog (MainPage sets an
            // acceptDestination for sequence imports only so that
            // a picked file can be named). accepted() handlers run
            // before navigateForward() reads the destination, so
            // nulling here is safe.
            acceptDestination = null
            selectCurrentFolder()
        }
    }

    Column {
        anchors.fill: parent
        spacing: 0

        DialogHeader {
            id: dialogHeader

            acceptText: picker.acceptText
            cancelText: qsTr("Cancel")
        }

        SilicaListView {
            id: fileList

            width: parent.width
            height: parent.height - dialogHeader.height

            model: folderModel
            clip: true

            header: Column {
                width: fileList.width
                spacing: 0

                Label {
                    x: Theme.horizontalPageMargin
                    width: parent.width - 2 * Theme.horizontalPageMargin
                    text: picker.displayPath()
                    color: Theme.secondaryColor
                    font.pixelSize: Theme.fontSizeSmall
                    wrapMode: Text.WrapAnywhere
                }

                ListItem {
                    width: fileList.width
                    height: Theme.itemSizeMedium
                    visible: !picker.atHome

                    Icon {
                        anchors.left: parent.left
                        anchors.leftMargin: Theme.paddingLarge
                        anchors.verticalCenter: parent.verticalCenter
                        width: Theme.iconSizeMedium
                        height: Theme.iconSizeMedium
                        source: "../images/icon-m-file-parent.svg"
                        color: Theme.primaryColor
                    }

                    onClicked: {
                        var path = picker.normalizedPath(picker.currentFolder)
                        var parentPath = path.substring(0, path.lastIndexOf("/"))
                        if (parentPath !== "")
                            picker.currentFolder = "file://" + parentPath
                    }
                }
            }

            delegate: ListItem {
                width: fileList.width
                height: Theme.itemSizeMedium

                Image {
                    id: rowIcon
                    anchors.left: parent.left
                    anchors.leftMargin: Theme.paddingLarge
                    anchors.verticalCenter: parent.verticalCenter
                    width: Theme.iconSizeMedium
                    height: Theme.iconSizeMedium
                    source: picker.fileIconSource(fileName, fileIsDir)
                    fillMode: Image.PreserveAspectFit
                }

                Label {
                    anchors.left: rowIcon.right
                    anchors.leftMargin: Theme.paddingMedium
                    anchors.right: parent.right
                    anchors.rightMargin: Theme.paddingLarge
                    anchors.verticalCenter: parent.verticalCenter
                    text: fileName
                    font.pixelSize: Theme.fontSizeMedium
                    truncationMode: TruncationMode.Fade
                    color: {
                        if (picker.pickedFileName !== ""
                                && picker.pickedFileName === fileName)
                            return Theme.highlightColor

                        return highlighted ? Theme.highlightColor
                                           : Theme.primaryColor
                    }
                }

                onClicked: {
                    if (fileIsDir) {
                        picker.currentFolder = fileURL
                    } else if (picker.selectionMode === "file") {
                        if (picker.isSequenceFile(fileName)) {
                            // Sequence files are only selected; the
                            // import happens after the naming dialog.
                            picker.filePicked = true
                            picker.pickedFile = fileURL
                            picker.pickedFileName = fileName.toString()
                            picker.fileSelected(fileURL, fileName)
                        } else {
                            picker.filePicked = true
                            picker.fileSelected(fileURL, fileName)
                            picker.accept()
                        }
                    }
                }
            }

            ViewPlaceholder {
                enabled: folderModel.status === FolderListModel.Ready
                         && folderModel.count === 0
                text: picker.emptyText
            }

            VerticalScrollDecorator {}
        }
    }

    FolderListModel {
        id: folderModel
        folder: picker.currentFolder
        showDirs: true
        showFiles: true
        showHidden: false
        showOnlyReadable: true
        sortField: FolderListModel.Name
        nameFilters: picker.nameFilters
    }
}
