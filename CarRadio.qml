import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import FmSdr 1.0
import QtQuick.Effects
import QtQml

Rectangle {
    width: 800
    height: 300
    radius: 12
    color: "#2b2b2b"
    property int pendingValue: tuningDial.value
    property bool isMuted: false
    property int currentStation: 0
    property bool isSeeking: false
    RowLayout {
        anchors.fill: parent
        anchors.margins: 20
        spacing: 30
        Radio {
            id: radio
        }
        ColumnLayout {
            width: 200
            Text {
                text: "Volume"
                Layout.alignment: Qt.AlignHCenter
                color: "#dddddd"
                font.pixelSize: 18
                font.weight: Font.DemiBold
            }
            Dial {
                id: volumeDial
                from: 0
                to: 1.0
                Layout.alignment: Qt.AlignHCenter
                onValueChanged: {
                    radio.volumeChanged(value)
                }
            }
            Button {
                text: "Scan"
                Layout.alignment: Qt.AlignHCenter
                onClicked: {
                    if(isSeeking) {
                        radio.seekStopped()
                        isSeeking = false
                    } else {
                        radio.seekStarted(currentStation)
                        isSeeking = true
                    }
                }
                background: ButtonBackground {
                    isActive: isSeeking
                }
            }
        }
        ColumnLayout {
            /* LCD DISPLAY */
            width: 600
            spacing: 30
            Rectangle {
                Layout.preferredWidth: 320
                Layout.preferredHeight: 80

                radius: 6
                color: "#0b1f14"
                border.color: "#1aff8c"
                border.width: 2

                Text {
                    anchors.centerIn: parent
                    text: (currentStation / 1000000.0).toFixed(1)
                    font.family: "monospace"    // replace with Digital-7 if available
                    font.pixelSize: 48
                    color: "#1aff8c"
                }
            }

            /* PRESET BUTTONS */
            RowLayout {
                Layout.alignment: Qt.AlignHCenter
                spacing: 10


                Repeater {
                    id: preset_buttons
                    model: 6
                    delegate: Button {
                        text: "P" + (index + 1)
                        Layout.preferredWidth: 45
                        property int frequency: -1
                        onPressAndHold: {
                            frequency = currentStation
                            radio.presetStored(index, currentStation)
                        }
                        onClicked:  {
                            currentStation = frequency
                            pendingValue = frequency
                            if(!throttleTimer.running){
                                throttleTimer.start()
                            }
                        }
                        background: ButtonBackground {
                            isActive: frequency > 0 && frequency == currentStation
                        }
                    }
                }
            }
        }
        ColumnLayout {
            width: 200
            Text {
                text: "Tune"
                Layout.alignment: Qt.AlignHCenter
                color: "#dddddd"
                font.pixelSize: 18
                font.weight: Font.DemiBold
            }
            Dial {
                id: tuningDial
                from: 89900000
                to: 107900000
                value: currentStation
                stepSize: 200000
                snapMode: Dial.SnapAlways
                Layout.alignment: Qt.AlignHCenter
                onValueChanged: {
                    currentStation = value
                    pendingValue = value
                    if(!throttleTimer.running){
                        throttleTimer.start()
                    }
                }
            }
            Timer {
                   id: throttleTimer
                   interval: 75
                   repeat: false
                   running: false
                   onTriggered: {
                       radio.stationChanged(pendingValue)
                   }
               }
            Button {
                id: muteButton
                text: "Mute"
                Layout.alignment: Qt.AlignHCenter
                onClicked: {
                    isMuted = !isMuted
                    if(isMuted) {
                        radio.muted()
                    }
                    else {
                        radio.unmuted()
                    }
                }
                background: Item {
                    anchors.fill: parent

                    // --- Base rubber button ---
                    Rectangle {
                        id: buttonBody2
                        anchors.fill: parent
                        radius: 6

                        // Slightly transparent warm off-white rubber
                        color: "#F4F4F0"
                        opacity: 0.92

                        border.width: 1
                        border.color: "#C8C8C0"

                        layer.enabled: true
                        layer.effect: MultiEffect {
                            // Soft depth shadow
                            shadowEnabled: true
                            shadowHorizontalOffset: 0
                            shadowVerticalOffset: 2
                            shadowBlur: 0.4
                            shadowColor: "#80000000"
                            shadowOpacity: 0.4
                        }
                    }

                    // --- Subtle inner highlight (rubber softness feel) ---
                    Rectangle {
                        anchors.fill: buttonBody2
                        radius: buttonBody2.radius
                        color: "white"
                        opacity: 0.15
                        visible: true
                    }

                    // --- Green LED illumination when active ---
                    Rectangle {
                        anchors.fill: buttonBody2
                        radius: buttonBody2.radius
                        visible: isMuted

                        color: "#00FF66"
                        opacity: 0.25

                        layer.enabled: true
                        layer.effect: MultiEffect {
                            blurEnabled: true
                            blur: 0.8

                            shadowEnabled: true
                            shadowHorizontalOffset: 0
                            shadowVerticalOffset: 0
                            shadowBlur: 1.0
                            shadowColor: "#00FF66"
                            shadowOpacity: 1.0
                        }

                        Behavior on opacity {
                            NumberAnimation { duration: 150 }
                        }
                        scale: isMuted ? 0.97 : 1.0
                        Behavior on scale { NumberAnimation { duration: 120 } }

                    }
                }

            }
        }
    }
    Component.onCompleted: {
        Qt.callLater(() => {
            radio.start()
        });
    }
    Connections {
        target: radio
        function onStationLoaded(value) {
            currentStation = value
            pendingValue = value
        }
        function onPresetLoaded(index, frequency) {
            preset_buttons.itemAt(index).frequency = frequency
        }
        function onVolumeLoaded(value) {
            volumeDial.value = value
        }
        function onMuteLoaded(initIsMuted) {
            isMuted = initIsMuted
        }
    }
}
