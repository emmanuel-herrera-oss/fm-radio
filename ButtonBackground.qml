import QtQuick 2.15
import QtQuick.Effects


Item {
    property bool isActive:false
                            anchors.fill: parent

                            // --- Base rubber button ---
                            Rectangle {
                                id: buttonBody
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
                                anchors.fill: buttonBody
                                radius: buttonBody.radius
                                color: "white"
                                opacity: 0.15
                                visible: true
                            }

                            // --- Green LED illumination when active ---
                            Rectangle {
                                anchors.fill: buttonBody
                                radius: buttonBody.radius
                                visible: isActive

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
                                scale: isActive ? 0.97 : 1.0
                                Behavior on scale { NumberAnimation { duration: 120 } }

                            }
                        }
