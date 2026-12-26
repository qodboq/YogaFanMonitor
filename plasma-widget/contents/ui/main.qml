import QtQuick
import QtQuick.Layouts
import org.kde.plasma.plasmoid
import QtQuick.Controls
import "../lib/YogaFanMonitor/FanMonitor"

PlasmoidItem {
    implicitWidth: 280
    implicitHeight: 230

    FanMonitor {
        id: fanMonitor
    }

    Rectangle {
        anchors.fill: parent
        color: "#252a34"
        radius: 14

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 16
            spacing: 12

            // Header
            Label {
                text: "Yoga Fan Monitor"
                color: "white"
                font.bold: true
                font.pixelSize: 17
            }

            // CPU temperature
            Rectangle {
                Layout.fillWidth: true
                Layout.preferredHeight: 55
                radius: 9
                color: "#343b49"

                RowLayout {
                    anchors.fill: parent
                    anchors.margins: 12

                    Label {
                        text: "CPU Temperature"
                        color: "#c5ccd8"
                        font.pixelSize: 13
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Label {
                        text: fanMonitor.cpuTemperature < 0
                            ? "-- °C"
                            : fanMonitor.cpuTemperature + " °C"
                        color: fanMonitor.cpuTemperature >= 85
                            ? "#ff625c"
                            : fanMonitor.cpuTemperature >= 70
                                ? "#ffb454"
                                : "#55d6a5"
                        font.bold: true
                        font.pixelSize: 21
                    }
                }
            }

            // Fan 1
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 5

                RowLayout {
                    Layout.fillWidth: true

                    Label {
                        text: "Fan 1"
                        color: "white"
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Label {
                        text: fanMonitor.fan1Rpm < 0
                            ? "Unavailable"
                            : fanMonitor.fan1Rpm + " / " + fanMonitor.fan1MaxRpm + " RPM"
                        color: "#c5ccd8"
                        font.pixelSize: 12
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 9
                    radius: 5
                    color: "#414957"
                    clip: true

                    Rectangle {
                        height: parent.height
                        width: parent.width * Math.max(0, Math.min(1,
                            fanMonitor.fan1MaxRpm > 0 && fanMonitor.fan1Rpm >= 0
                                ? fanMonitor.fan1Rpm / fanMonitor.fan1MaxRpm
                                : 0))
                        radius: 5

                        color: fanMonitor.fan1Rpm < 0 ? "#777777"
                            : fanMonitor.fan1Rpm / fanMonitor.fan1MaxRpm >= 0.75 ? "#ff625c"
                            : fanMonitor.fan1Rpm / fanMonitor.fan1MaxRpm >= 0.50 ? "#ffb454"
                            : "#55d6a5"
                    }
                }
            }

            // Fan 2
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 5

                RowLayout {
                    Layout.fillWidth: true

                    Label {
                        text: "Fan 2"
                        color: "white"
                    }

                    Item {
                        Layout.fillWidth: true
                    }

                    Label {
                        text: fanMonitor.fan2Rpm < 0
                            ? "Unavailable"
                            : fanMonitor.fan2Rpm + " / " + fanMonitor.fan2MaxRpm + " RPM"
                        color: "#c5ccd8"
                        font.pixelSize: 12
                    }
                }

                Rectangle {
                    Layout.fillWidth: true
                    height: 9
                    radius: 5
                    color: "#414957"
                    clip: true

                    Rectangle {
                        height: parent.height
                        width: parent.width * Math.max(0, Math.min(1,
                            fanMonitor.fan2MaxRpm > 0 && fanMonitor.fan2Rpm >= 0
                                ? fanMonitor.fan2Rpm / fanMonitor.fan2MaxRpm
                                : 0))
                        radius: 5

                        color: fanMonitor.fan2Rpm < 0 ? "#777777"
                            : fanMonitor.fan2Rpm / fanMonitor.fan2MaxRpm >= 0.75 ? "#ff625c"
                            : fanMonitor.fan2Rpm / fanMonitor.fan2MaxRpm >= 0.50 ? "#ffb454"
                            : "#55d6a5"
                    }
                }
            }
        }
    }
}
