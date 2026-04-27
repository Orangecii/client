import QtQuick
import QtQuick.Controls

ApplicationWindow {
visible: true
width: 520
height: 650
title: "Monitor Client"


color: "#0f172a"

Column {
    anchors.fill: parent
    anchors.margins: 12
    spacing: 12

    // Title
    Text {
        text: "📡 Realtime Telemetry"
        color: "#e2e8f0"
        font.pixelSize: 22
        font.bold: true
    }

    // Telemetry card
    Rectangle {
        width: parent.width
        height: 200
        radius: 12
        color: "#1e293b"

        Column {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 6

            Text {
                text: "Live Data"
                color: "#94a3b8"
                font.pixelSize: 14
            }

            // ===== HEADER =====
            Rectangle {
                width: parent.width
                height: 30
                color: "transparent"

                Row {
                    anchors.fill: parent
                    anchors.margins: 6

                    Text {
                        width: 120
                        text: "Time"
                        color: "#94a3b8"
                        font.bold: true
                    }

                    Text {
                        width: 80
                        text: "Temp"
                        color: "#94a3b8"
                        font.bold: true
                        horizontalAlignment: Text.AlignRight
                    }

                    Text {
                        width: 80
                        text: "CPU"
                        color: "#94a3b8"
                        font.bold: true
                        horizontalAlignment: Text.AlignRight
                    }
                }
            }

            // List
            ListView {
                id: listView
                width: parent.width
                height: 130
                model: telemetryModel
                clip: true

                delegate: Rectangle {
                    width: listView.width
                    height: 32
                    radius: 6
                    color: index % 2 === 0 ? "#334155" : "#1e293b"

                    Row {
                        anchors.fill: parent
                        anchors.margins: 6

                        Text {
                            width: 120
                            text: model.text.split(",")[0]
                            color: "#38bdf8"
                        }

                        Text {
                            width: 80
                            text: model.text.split(",")[1] + "°C"
                            color: "#facc15"
                            horizontalAlignment: Text.AlignRight
                        }

                        Text {
                            width: 80
                            text: model.text.split(",")[2] + "%"
                            color: "#4ade80"
                            horizontalAlignment: Text.AlignRight
                        }
                    }
                }
            }
        }
    }

    // Button
    Row {
        spacing: 10

        Button {
            text: "Connect"
            onClicked: client.connectToServer()
        }

        Button {
            text: "Request Log"
            onClicked: {
                progress.value = 0
                client.requestLog()
            }
        }
    }

    // Progress
    Rectangle {
        width: parent.width
        height: 70
        radius: 10
        color: "#1e293b"

        Column {
            anchors.fill: parent
            anchors.margins: 10

            Text {
                text: "Download Progress"
                color: "#94a3b8"
            }

            ProgressBar {
                id: progress
                from: 0
                to: 100
                value: 0

                Behavior on value {
                    NumberAnimation { duration: 300 }
                }
            }

            Text {
                text: progress.value + "%"
                color: "#e2e8f0"
                font.pixelSize: 12
            }
        }
    }

    // Log pannel
    Rectangle {
        width: parent.width
        height: 200
        radius: 12
        color: "#1e293b"

        Column {
            anchors.fill: parent
            anchors.margins: 10
            spacing: 8   // 🔥 thêm spacing cho đẹp

            Text {
                text: "📜 Logs"
                color: "#94a3b8"
            }

            ListView {
                id: logView
                width: parent.width
                height: parent.height - 30   // 🔥 trừ chiều cao title
                model: logModel
                clip: true

                delegate: Text {
                    text: model.text
                    color: "#e2e8f0"
                    font.pixelSize: 12
                    wrapMode: Text.Wrap
                }
            }
        }
    }
}

// Model
ListModel { id: telemetryModel }
ListModel { id: logModel }

// Socket events
Connections {
    target: client

    function onTelemetryReceived(data) {
        if (telemetryModel.count > 50)
            telemetryModel.remove(0)

        telemetryModel.append({ text: data })
        listView.positionViewAtEnd()
    }

    function onLogMessage(msg) {
        logModel.append({ text: msg })
        logView.positionViewAtEnd()
    }

    function onProgressChanged(p) {
        progress.value = p
    }
}

}
