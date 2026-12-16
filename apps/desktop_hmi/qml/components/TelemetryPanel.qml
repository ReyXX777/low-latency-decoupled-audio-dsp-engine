import QtQuick
import QtQuick.Controls
Column { spacing: 8; Label { text: "Telemetry"; font.bold: true } Label { text: "Peak: " + engine.peak } Label { text: "XRun counter + health in Observability.getHealthReport()" } Label { text: "Degraded mode bypasses heavy nodes + widens period."; wrapMode: Text.Wrap; width: 320 } }
