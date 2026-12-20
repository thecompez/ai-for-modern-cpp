import QtQuick

Window {
    width: 320
    height: 160
    visible: true
    title: "Qt import std qualification"

    ResultBridge {
        id: bridge
    }

    Text {
        objectName: "medianLabel"
        anchors.centerIn: parent
        text: qsTr("Median: %1").arg(bridge.value)
    }
}
