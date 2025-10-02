/***
 * Warthog Robotics
 * University of Sao Paulo (USP) at Sao Carlos
 * http://www.warthog.sc.usp.br/
 *
 * This file is part of WREye project.
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 ***/

#ifndef EYECLIENT_H
#define EYECLIENT_H

#include "include/entity/entity.h"
#include "include/entity/eyebase.h"
#include "include/utils/wrtimer.h"
#include <3rdparty/vision_client/robocup_ssl_client.h>
#include <QHash>
#include <QReadWriteLock>

#define CLIENT_DISCONNECTED_TIME 500 // ms

class EyeClient : public Entity {
public:
  EyeClient(int visionPort = 10006);
  ~EyeClient();

  bool hasDetectionUpdate();
  bool hasGeometryUpdate();

  float fpsDetection();
  float fpsGeometry();
  virtual int numCameras() = 0;
  int visionPort() { return _visionPort; }
  void setVisionPort(int visionPort);

  QString name();

protected:
  // Camera and packets info
  QReadWriteLock _packetsMutex;

  // FPS calc
  QMutex _fpsMutex;
  WRTimer _freqDetectionTimer;
  QList<float> _fpsDetection;
  WRTimer _freqGeometryTimer;
  QList<float> _fpsGeometry;
  static const int MAX_FPS_COUNT = 15;

  // Flags
  bool _hasDetectionUpdate;
  bool _hasGeometryUpdate;

  // Vision system client (to receive camera data)
  RoboCupSSLClient *_vision;

private:
  void initialization();
  void finalization();

  // Vision system parameters
  int _visionPort;
  QMutex _portMutex;
};

#endif // EYECLIENT_H
