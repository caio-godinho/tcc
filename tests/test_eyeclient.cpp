#include "include/entity/eyeclient/ssleyeclient.h"
#include <QDebug>
#include <qlogging.h>

int main() {
  qInfo() << "Running Test EyeClient";

  QList<SSL_DetectionFrame> *fl = new QList<SSL_DetectionFrame>();
  SSLEyeClient client = SSLEyeClient(10020);
  client.start();

  qInfo() << "Vision Port: " << client.visionPort();

  while (true) {
    *fl = client.getDetectionData();

    if (!client.hasDetectionUpdate()) {
      continue;
    }

    QList<SSL_DetectionFrame>::const_iterator it;
    for (it = fl->constBegin(); it != fl->constEnd(); it++) {
      SSL_DetectionFrame frame = *it;
      qInfo() << "Frame number: " << frame.frame_number() << "\n"
              << "Camera ID: " << frame.camera_id() << "\n"
              << "Ball x: " << frame.balls().begin()->x() << "\n"
              << "Ball y: " << frame.balls().begin()->y() << "\n"
              << "Ball Confidence: " << frame.balls().begin()->confidence();
    }
  }

  return 0;
}
