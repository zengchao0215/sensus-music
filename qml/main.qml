import QtQuick 2.0

Rectangle {
    id: screen
    width: 768
    height: 1024
    color: "#111d30"

    readonly property bool fullscreen: Viewer.renderState === 3
    readonly property real tileTop: isHeadUnit ? Viewer.renderY - headUnitView.canvasTop : 0
    property bool showLibrary: false

    Timer {
        // Match the Tetris startup: wait for the shell to open the tile,
        // then request its fullscreen layout.
        interval: 850
        repeat: true
        running: Viewer.renderState === 1
        onTriggered: Viewer.openFullscreenView()
    }

    Item {
        id: tile
        objectName: "musicTile"
        x: isHeadUnit ? Math.max(0, Viewer.renderX) : 0
        y: Math.max(0, screen.tileTop)
        width: isHeadUnit ? Math.max(0, Math.min(screen.width, Viewer.renderX + Viewer.renderWidth) - x) : screen.width
        height: isHeadUnit ? Math.max(0, Math.min(screen.height, screen.tileTop + Viewer.renderHeight) - y) : screen.height
        clip: true
        visible: screen.fullscreen

        Text {
            id: title
            anchors.top: parent.top
            anchors.left: parent.left
            anchors.margins: 20
            text: "Sensus Music"
            color: "#f0f6ff"
            font.pixelSize: 36
            font.bold: true
        }

        LibraryTab {
            id: nowPlaying
            objectName: "nowPlayingTab"
            anchors.top: title.bottom
            anchors.topMargin: 18
            anchors.left: title.left
            width: (tile.width - 52) / 2
            label: qsTr("Now playing")
            active: !screen.showLibrary
            onActivated: screen.showLibrary = false
        }

        LibraryTab {
            id: library
            objectName: "libraryTab"
            anchors.top: nowPlaying.top
            anchors.left: nowPlaying.right
            anchors.leftMargin: 12
            width: nowPlaying.width
            label: qsTr("Library")
            active: screen.showLibrary
            onActivated: screen.showLibrary = true
        }

        Rectangle {
            anchors.top: nowPlaying.bottom
            anchors.topMargin: 18
            anchors.left: nowPlaying.left
            anchors.right: library.right
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 20
            radius: 12
            color: "#172439"
            border.color: "#354861"

            Text {
                objectName: "emptyState"
                anchors.centerIn: parent
                width: Math.max(0, parent.width - 36)
                horizontalAlignment: Text.AlignHCenter
                wrapMode: Text.WordWrap
                text: screen.showLibrary ? qsTr("No tracks in the library") : qsTr("No track playing")
                font.pixelSize: 24
                color: "#aebed1"
            }
        }
    }
}
