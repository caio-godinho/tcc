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

#ifndef EYEUPDATER_H
#define EYEUPDATER_H

#include "3rdparty/proto/messages_robocup_ssl_detection.pb.h"
#include "src/entity/entity.h"
#include "src/entity/eyeclient/ssleyeclient.h"
#include "src/filters/kalmanfilters/robotskalmanfilter.h"
#include "src/filters/lossfilter.h"
#include "src/filters/mergefilter.h"
#include "src/filters/noisefilter.h"
#include "src/logstorage/logstorage.h"
#include "src/utils/fieldarea.h"
#include "src/worldstate/worldstate.h"
#include <GEARSystem/sensor.hh>
#include <QHash>
#include <qcontainerfwd.h>
#include <qlist.h>
#include <qsemaphore.h>

#define YELLOW_TEAM_ID static_cast<int>(EyeTeam::Color::YELLOW)
#define BLUE_TEAM_ID static_cast<int>(EyeTeam::Color::BLUE)

class EyeUpdater : public Entity {
public:
  EyeUpdater(SSLEyeClient *eyeClient);
  ~EyeUpdater();

  QString name();

  WorldState &getWorldState();

  const Ball &getTrackedBallObject() const;
  const Ball &getRawBallObject() const;

  bool isRawBallListEmpty() const;
  bool isTrackedBallListEmpty() const;

  bool hasDetectionUpdates(int timeout) const;
  bool hasGeometryUpdates() const;

  SSL_GeometryFieldSize getFieldGeometry() const;
  void setFieldLimit(FieldAreas::FieldArea fieldLimit) {
    _fieldLimit = fieldLimit;
  }
  FieldAreas::FieldArea fieldLimit() const { return _fieldLimit; }

private:
  void initialization(); // Called on the beginning of the run() method
  void finalization();   // Called on the end of the run() method
  void loop();           // Called on the run() method

  void updateTeamFromVision(const SSL_DetectionRobot &visionRobot,
                            EyeTeam &team);
  void updateRawWorld(const SSL_DetectionFrame &frame,
                      QMap<EyeTeam::Color, EyeTeam> &rawTeams,
                      QList<Ball> &rawBalls);
  void printWorldState(QMap<EyeTeam::Color, EyeTeam> teams,
                       QVector<Ball> balls); // For debugging
  void printTrackedWorldState();
  void updateToSensor(QMap<EyeTeam::Color, EyeTeam> teams, Ball ball);
  void processGeometryData(const SSL_GeometryData &geometryData);
  void logRobots(QMap<EyeTeam::Color, EyeTeam> rawTeams,
                 QMap<EyeTeam::Color, EyeTeam> trackedTeams,
                 std::string dirName, double timeStamp);
  std::string colorToString(EyeTeam::Color color);

  // Filters
  NoiseFilter _noiseFilter;
  LossFilter _lossFilter;
  MergeFilter _mergeFilter;
  RobotsKalmanFilter _robotsKalmanFilter;

  QHash<int, WorldState> _worldStateFrames;
  QHash<int, WorldState> _previousWorldStateFrames;
  WorldState _finalWorldState;
  SSLEyeClient *_eyeClient;
  QList<SSL_DetectionFrame> _camerasCurrFrames;
  mutable QSemaphore _newDetectionUpdates;
  mutable QSemaphore _newGeometryUpdates;
  FieldAreas::FieldArea _fieldLimit;

  Sensor _sensor;

  // Logs
  WRTimer _logTimer;
  LogStorage _log;
};

#endif // EYEUPDATER.H
