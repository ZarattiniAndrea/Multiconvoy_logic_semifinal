import QtQuick 2.15
import QtQuick.Controls 2.15

ApplicationWindow {
    id: window
    width: 1366
    height: 768
    visible: true
    title: "Demo Qt Quick"

    StackView {
        id: stack
        anchors.fill: parent
        initialItem: MainPage {
            stackView: stack
        }
    }
}

