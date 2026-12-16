import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import RaeHmi
ApplicationWindow {
  visible: true; width: 960; height: 640; title: "Realtime Audio Engine — Control / UI"
  ColumnLayout { anchors.fill: parent; anchors.margins: 16; spacing: 12
    TransportBar {}
    RowLayout {
      ColumnLayout { Label { text: "Gain"; } Slider { from: 0; to: 1; value: 0.8; onMoved: engine.setGain(value) } Label { text: "Pan"; } Slider { from: -1; to: 1; value: 0; onMoved: engine.setPan(value) } Label { text: "Cutoff (Hz)"; } Slider { from: 200; to: 16000; value: 12000; onMoved: engine.setCutoff(value) } }
      TelemetryPanel {}
    }
    Label { text: "State: " + engine.state; font.bold: true }
    Label { text: "Every callback: 128 frames @ 48kHz — commands via lock-free ring, output finite + limited."; wrapMode: Text.Wrap }
  }
}
