// MainPage.qml
import QtQuick 2.15
import QtQuick.Controls 2.15

Page {
    property StackView stackView
    Image {
        anchors.fill: parent
        source: "file:///C:/Users/zarat/Documents/Frontend_rulliera/immagini/mainpage.jpg"
        fillMode: Image.PreserveAspectCrop

        Text{
            id: text1
            x: 160
            y: 50
            width: 642
            height: 171
            color: "#eee4e4"
            text: qsTr("BENVENUTO")
            font.pixelSize: 80
        }

        Text{
            id: text2
            x: 160
            y: 180
            width: 321
            height: 110
            color: "#eee4e4"
            text: qsTr("Clicca il pulsante per accedere")
            font.pixelSize: 35
        }

        Button {
            id: button
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 50
            width: 200
            height: 50
            text: qsTr("ACCEDI")

            onClicked: {
                stackView.push(Qt.resolvedUrl("secondpage.qml"), {
                    stackView: stackView
                })
            }
        }
    }
}
