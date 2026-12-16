#pragma once
#include <QObject>
#include "engine_orchestrator/Orchestrator.h"
namespace rae {
// Qt bridge: QML talks only to this controller, never to DSP/HAL directly.
class EngineController : public QObject {
  Q_OBJECT
  Q_PROPERTY(QString state READ state NOTIFY stateChanged)
  Q_PROPERTY(float peak READ peak NOTIFY telemetryChanged)
public:
  explicit EngineController(QObject* parent=nullptr);
  Q_INVOKABLE void start(); Q_INVOKABLE void stop();
  Q_INVOKABLE void setGain(double v); Q_INVOKABLE void setCutoff(double v); Q_INVOKABLE void setPan(double v);
  QString state() const; float peak() const { return peak_; }
signals: void stateChanged(); void telemetryChanged();
private:
  std::unique_ptr<EngineOrchestrator> engine_; float peak_=0;
};
} // namespace rae
