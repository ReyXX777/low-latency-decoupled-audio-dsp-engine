#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include "EngineController.h"
int main(int argc,char** argv){
  QGuiApplication app(argc,argv);
  QQmlApplicationEngine engine;
  rae::EngineController controller;
  engine.rootContext()->setContextProperty("engine", &controller);
  engine.load(QUrl(QStringLiteral("qrc:/RaeHmi/qml/Main.qml")));
  if(engine.rootObjects().isEmpty()) return -1;
  return app.exec();
}
