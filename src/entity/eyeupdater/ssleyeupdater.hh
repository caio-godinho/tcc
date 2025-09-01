#ifndef SSLEYEUPDATER_HH
#define SSLEYEUPDATER_HH

#include <src/entity/eyeclient/ssleyeclient.h>
#include <src/entity/eyeupdater/eyeupdater.hh>

class SSLEyeUpdater : public EyeUpdater {
public:
  SSLEyeUpdater(SSLEyeClient *eyeClient,
                FieldAreas::FieldArea fieldLimit = FieldAreas::ALL,
                bool enableLossFilter = true, bool enableKalmanFilter = true,
                bool enableNoiseFilter = true, bool debugDetection = false,
                bool debugGeometry = false, bool writeLogs = true);

  SSL_GeometryFieldSize getFieldGeometry() const;

private:
  void loop();

  SSLEyeClient *_eyeClient;

  void processDetectionData(const QList<SSL_DetectionFrame> &detectionFrames);
  void processGeometryData(const SSL_GeometryData &geometryData);

  QList<std::pair<int, SSL_DetectionBall>>
  parseCamerasBalls(const QList<SSL_DetectionFrame> &detectionFrames) const;
  QHash<int, std::pair<int, SSL_DetectionRobot>>
  parseCamerasRobots(const QList<SSL_DetectionFrame> &detectionFrames) const;

  void processBalls(const QList<std::pair<int, SSL_DetectionBall>> &balls);
  void
  processRobots(const QHash<int, std::pair<int, SSL_DetectionRobot>> &robots);
};

#endif // SSLEYEUPDATER_HH
