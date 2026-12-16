import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
RowLayout { Button { text: "Start"; onClicked: engine.start() } Button { text: "Stop"; onClicked: engine.stop() } Label { text: "Preset: Default  •  Fallback: 44.1kHz / 256 frames / degraded" } }
