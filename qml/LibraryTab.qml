import QtQuick 2.0

Rectangle {
    id: tab
    height: 62
    radius: 8
    color: hit.pressed ? "#3c4c64" : active ? "#25364f" : "#172439"
    border.color: active ? "#69d7b7" : "#354861"
    property string label
    property bool active
    signal activated()

    Text {
        anchors.centerIn: parent
        color: "#f0f6ff"
        font.pixelSize: 22
        text: tab.label
    }

    MouseArea {
        id: hit
        anchors.fill: parent
        onClicked: tab.activated()
    }
}
