#include "include/entity/eyeclient/ssleyeclient.h"

SSLEyeClient::SSLEyeClient(int visionPort) : EyeClient(visionPort) {
  _geometryPacket.Clear();
}

QList<SSL_DetectionFrame> SSLEyeClient::getDetectionData() {
  _packetsMutex.lockForRead();
  QList<SSL_DetectionFrame> retn = _detectionPackets.values();
  _packetsMutex.unlock();
  return retn;
}

SSL_GeometryData SSLEyeClient::getGeometryData() {
  _packetsMutex.lockForRead();
  SSL_GeometryData retn = _geometryPacket;
  _packetsMutex.unlock();
  return retn;
}

void SSLEyeClient::loop() {
  SSL_WrapperPacket packet;

  // Wait for packet
  if (_vision->receive(packet)) {

    // Check if packet contains detection data
    if (packet.has_detection()) {

      // Calc detection FPS
      _fpsMutex.lock();
      _freqDetectionTimer.stop();
      _fpsDetection.append(1000 / _freqDetectionTimer.timemsec());
      if (_fpsDetection.size() > MAX_FPS_COUNT)
        _fpsDetection.takeAt(0);
      _freqDetectionTimer.start();
      _fpsMutex.unlock();

      // Get detection data
      SSL_DetectionFrame currDetection = packet.detection();

      // Store detection packet for camera
      const int currCam = currDetection.camera_id();
      _packetsMutex.lockForWrite();
      _detectionPackets.insert(currCam, currDetection);
      _packetsMutex.unlock();

      // Flag
      _hasDetectionUpdate = true;
    }

    // Check if packet contains geometry data
    if (packet.has_geometry()) {

      // Calc geometry FPS
      _fpsMutex.lock();
      _freqGeometryTimer.stop();
      _fpsGeometry.append(1000 / _freqGeometryTimer.timemsec());
      if (_fpsGeometry.size() > MAX_FPS_COUNT)
        _fpsGeometry.takeAt(0);
      _freqGeometryTimer.start();
      _fpsMutex.unlock();

      // Store geometry data
      _packetsMutex.lockForWrite();
      _geometryPacket = packet.geometry();
      _packetsMutex.unlock();

      // Flag
      _hasGeometryUpdate = true;
    }
  }
}

int SSLEyeClient::numCameras() {
  _fpsMutex.lock();

  // Check last packet reception time
  _freqDetectionTimer.stop();
  if (_freqDetectionTimer.timemsec() > CLIENT_DISCONNECTED_TIME)
    _detectionPackets.clear();

  _fpsMutex.unlock();

  return _detectionPackets.size();
}
