#include "3rdparty/proto/messages_robocup_ssl_detection_tracked.pb.h"
#include "3rdparty/proto/messages_robocup_ssl_wrapper.pb.h"
#include "config/constants.h"
#include <QDebug>
#include <qlogging.h>
#include <src/entity/eyeclient/ssleyeclient.h>

int main() {
  qInfo() << "Running";

  QList<SSL_DetectionFrame> *fl = new QList<SSL_DetectionFrame>();
  SSLEyeClient client = SSLEyeClient(10020);
  client.start();

  while (true) {
    *fl = client.getDetectionData();

    // qInfo() << "Vision Port: " << client.visionPort();

    if (!client.hasDetectionUpdate()) {
      // qInfo() << "No Detection Update";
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
