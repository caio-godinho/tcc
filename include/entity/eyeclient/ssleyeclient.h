#ifndef SSLEYECLIENT_HH
#define SSLEYECLIENT_HH

#include "include/entity/eyeclient/eyeclient.h"

class SSLEyeClient : public EyeClient {
public:
  SSLEyeClient(int visionPort);

  QList<SSL_DetectionFrame> getDetectionData();
  SSL_GeometryData getGeometryData();

  int numCameras();

private:
  void loop();

  QHash<int, SSL_DetectionFrame> _detectionPackets;
  SSL_GeometryData _geometryPacket;
};

#endif // SSLEYECLIENT_HH
