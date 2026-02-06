import QtQuick 2.15
import QtQuick.Controls 2.15

Page {
    id: secondPage
    title: "Seconda Pagina"
    property StackView stackView

    Rectangle {
        anchors.fill: parent
        color: "#071726"

        // Pulsante per tornare indietro
        Button {
            y: 403
            anchors.horizontalCenter: parent.horizontalCenter
            anchors.bottom: parent.bottom
            anchors.bottomMargin: 27
            anchors.horizontalCenterOffset: 0
            width: 200
            height: 50
            text: "TORNA INDIETRO"

            onClicked: {
                // Torna alla pagina precedente nello StackView
                stackView.pop()
            }
        }

        Grid {
            id: grid
            x: 34
            y: 41
            width: 1299
            height: 598
            leftPadding: 10
            spacing: 40
            rows: 2
            columns: 6

            Text {
                id: text1
                color: "#ffffff"
                text: qsTr("RULL")
                font.pixelSize: 30
                font.bold: true
            }

            Text {
                id: text2
                color: "#ffffff"
                text: qsTr("Time")
                font.pixelSize: 30
                font.bold: true
            }

            Text {
                id: text3
                color: "#ffffff"
                text: qsTr("Qnt. Ordine")
                font.pixelSize: 30
                font.bold: true
            }

            Text {
                id: text4
                color: "#ffffff"
                text: qsTr("Qnt. Pezzi")
                font.pixelSize: 30
                font.bold: true
            }

            Text {
                id: text5
                color: "#ffffff"
                text: qsTr("Kanban Container")
                font.pixelSize: 30
                font.bold: true
            }

            Text {
                id: text6
                color: "#ffffff"
                text: qsTr("Stato Ordine")
                font.pixelSize: 30
                font.bold: true
            }

            Text {
                id: primorullid
                color: "#ffffff"
                text: qsTr("1")
                font.pixelSize: 25
            }

            Text {
                id: primotimestamp
                color: "#ffffff"
                text: rullieraModel.dataOra
                font.pixelSize: 25
            }

            Text {
                id: primoqntord
                color: "#ffffff"
                text: rullieraModel.pezzi
                font.pixelSize: 25
            }

            Text {
                id: primoqntpez
                color: "#ffffff"
                text: rullieraModel.quantita
                font.pixelSize: 25
            }

            Row {
                id: row
                    spacing: 5

                    Repeater {
                        model: 10   // numero rettangoli

                        Rectangle {
                            width: 25
                            height: 25
                            radius: 3

                            color: {
                                            if (index < rullieraModel.quantita) {
                                                return rullieraModel.quantita < 5
                                                       ? "#ffcc00"   // giallo
                                                       : "#00db2a"   // verde
                                            }
                                            return "#444444"          // spento
                                        }
                        }
                    }
            }
            /*
                id: row
                width: 290
                height: 400
                bottomPadding: 3
                spacing: 5
                padding: 5
                topPadding: 8

                Rectangle {
                    id: rectangle
                    width: 25
                    height: 25
                    color: "#00db2a"
                    border.width: 0
                }

                Rectangle {
                    id: rectangle1
                    width: 25
                    height: 25
                    color: "#00db2a"
                    border.color: "#000000"
                    border.width: 0
                }

                Rectangle {
                    id: rectangle2
                    width: 25
                    height: 25
                    color: "#00db2a"
                    border.width: 0
                }

                Rectangle {
                    id: rectangle3
                    width: 25
                    height: 25
                    color: "#00db2a"
                    border.width: 0
                }

                Rectangle {
                    id: rectangle4
                    width: 25
                    height: 25
                    color: "#00db2a"
                    border.width: 0
                }

                Rectangle {
                    id: rectangle5
                    width: 25
                    height: 25
                    color: "#00db2a"
                    border.width: 0
                }

                Rectangle {
                    id: rectangle6
                    width: 25
                    height: 25
                    color: "#00db2a"
                    border.width: 0
                }

                Rectangle {
                    id: rectangle7
                    width: 25
                    height: 25
                    color: "#00db2a"
                }

                Rectangle {
                    id: rectangle8
                    width: 25
                    height: 25
                    color: "#00db2a"
                }

                Rectangle {
                    id: rectangle9
                    width: 25
                    height: 25
                    color: "#00db2a"
                }
            }
            */

            Text {
                id: primostatoord
                color: "#ffffff"
                text: rullieraModel.stato
                font.pixelSize: 25
            }
        }
    }
}
